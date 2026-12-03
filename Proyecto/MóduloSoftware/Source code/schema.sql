-- =====================================================================
-- SIRAM-IoT · Esquema de base de datos para Supabase
-- Ejecutar completo en: Supabase > SQL Editor > New query > Run
-- =====================================================================

-- pgcrypto viene instalado en Supabase (schema "extensions").
create extension if not exists pgcrypto with schema extensions;

-- ---------------------------------------------------------------------
-- 1. Tabla de dispositivos (cada ESP32 tiene un id y un token secreto)
-- ---------------------------------------------------------------------
create table if not exists public.dispositivos (
  id          text primary key,                 -- ej. 'siram-01'
  nombre      text not null,
  token_hash  text not null,                    -- token cifrado con bcrypt
  creado_en   timestamptz not null default now()
);

-- ---------------------------------------------------------------------
-- 2. Tabla de lecturas de sensores
-- ---------------------------------------------------------------------
create table if not exists public.lecturas (
  id                 bigint generated always as identity primary key,
  dispositivo_id     text not null references public.dispositivos(id) on delete cascade,
  creado_en          timestamptz not null default now(),   -- hora del servidor
  temperatura        real,       -- °C   (null si el DHT11 falló)
  humedad_aire       real,       -- %RH  (null si el DHT11 falló)
  humedad_suelo_raw  integer,    -- valor ADC 0-4095
  humedad_suelo_pct  real,       -- % calculado con la calibración
  hay_agua           boolean not null,
  bomba_encendida    boolean not null,

  constraint chk_temp  check (temperatura       is null or temperatura       between -20 and 80),
  constraint chk_haire check (humedad_aire      is null or humedad_aire      between 0 and 100),
  constraint chk_raw   check (humedad_suelo_raw is null or humedad_suelo_raw between 0 and 4095),
  constraint chk_pct   check (humedad_suelo_pct is null or humedad_suelo_pct between 0 and 100)
);

create index if not exists idx_lecturas_disp_fecha
  on public.lecturas (dispositivo_id, creado_en desc);

-- ---------------------------------------------------------------------
-- 3. Seguridad (Row Level Security)
--    - Nadie puede insertar directamente en las tablas.
--    - La página web (clave publishable) solo puede LEER lecturas.
--    - El ESP32 inserta mediante la función insertar_lectura(),
--      que valida el token del dispositivo.
-- ---------------------------------------------------------------------
alter table public.dispositivos enable row level security;
alter table public.lecturas     enable row level security;

-- (sin políticas en "dispositivos" => nadie la lee ni la modifica vía API)

drop policy if exists "lectura publica de lecturas" on public.lecturas;
create policy "lectura publica de lecturas"
  on public.lecturas for select
  to anon, authenticated
  using (true);

grant select on public.lecturas to anon, authenticated;

-- ---------------------------------------------------------------------
-- 4. Función que usa el ESP32 para registrar una lectura
--    POST https://<proyecto>.supabase.co/rest/v1/rpc/insertar_lectura
-- ---------------------------------------------------------------------
create or replace function public.insertar_lectura(
  p_dispositivo   text,
  p_token         text,
  p_temperatura   real,
  p_humedad_aire  real,
  p_suelo_raw     integer,
  p_suelo_pct     real,
  p_hay_agua      boolean,
  p_bomba         boolean
)
returns void
language plpgsql
security definer
set search_path = ''
as $$
declare
  v_hash text;
begin
  select d.token_hash into v_hash
  from public.dispositivos d
  where d.id = p_dispositivo;

  if v_hash is null
     or v_hash <> extensions.crypt(p_token, v_hash) then
    raise exception 'Dispositivo o token invalido' using errcode = '28000';
  end if;

  insert into public.lecturas (
    dispositivo_id, temperatura, humedad_aire,
    humedad_suelo_raw, humedad_suelo_pct, hay_agua, bomba_encendida
  ) values (
    p_dispositivo, p_temperatura, p_humedad_aire,
    p_suelo_raw, p_suelo_pct, p_hay_agua, p_bomba
  );
end;
$$;

revoke all on function public.insertar_lectura(text, text, real, real, integer, real, boolean, boolean) from public;
grant execute on function public.insertar_lectura(text, text, real, real, integer, real, boolean, boolean) to anon, authenticated;

-- ---------------------------------------------------------------------
-- 5. Función de resumen para las gráficas (promedia por intervalos,
--    así la web no descarga miles de filas)
-- ---------------------------------------------------------------------
create or replace function public.lecturas_resumen(
  p_dispositivo text,
  p_desde       timestamptz,
  p_intervalo   interval
)
returns table (
  momento        timestamptz,
  temperatura    real,
  humedad_aire   real,
  humedad_suelo  real,
  hubo_riego     boolean
)
language sql
stable
security invoker
set search_path = ''
as $$
  select
    date_bin(greatest(p_intervalo, interval '1 minute'), l.creado_en, timestamptz '2000-01-01') as momento,
    avg(l.temperatura)::real,
    avg(l.humedad_aire)::real,
    avg(l.humedad_suelo_pct)::real,
    bool_or(l.bomba_encendida)
  from public.lecturas l
  where l.dispositivo_id = p_dispositivo
    and l.creado_en >= greatest(p_desde, now() - interval '31 days')
  group by 1
  order by 1;
$$;

grant execute on function public.lecturas_resumen(text, timestamptz, interval) to anon, authenticated;

-- ---------------------------------------------------------------------
-- 6. Activar Realtime para que la web se actualice sola
-- ---------------------------------------------------------------------
do $$
begin
  if not exists (
    select 1 from pg_publication_tables
    where pubname = 'supabase_realtime' and schemaname = 'public' and tablename = 'lecturas'
  ) then
    alter publication supabase_realtime add table public.lecturas;
  end if;
end $$;

-- ---------------------------------------------------------------------
-- 7. Registrar tu ESP32
--    CAMBIA 'GhxyQUio3-WM1h2ixEYiGiffL-7T5S17lLMQOQyl' por un texto largo y aleatorio
--    (mínimo 20 caracteres). El MISMO texto va en secrets.h del ESP32.
-- ---------------------------------------------------------------------
insert into public.dispositivos (id, nombre, token_hash)
values (
  'siram-01',
  'SIRAM-IoT prototipo',
  extensions.crypt('GhxyQUio3-WM1h2ixEYiGiffL-7T5S17lLMQOQyl', extensions.gen_salt('bf'))
)
on conflict (id) do update set token_hash = excluded.token_hash;
