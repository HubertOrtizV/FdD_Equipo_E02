# Módulo de Software – SIRAM-IoT

Arquitectura de software y telemetría IoT del **Sistema Inteligente de Riego Automatizado y Monitoreo (SIRAM-IoT)**, desarrollado por el Equipo 02 (UPCH).

## Enlace de acceso al Dashboard Web
- **Plataforma en vivo:** https://aldayervargas.github.io/SIRAM-IoT/

## Arquitectura
`ESP32 (siram_iot.ino)` → HTTPS → `Supabase (schema.sql)` → Realtime → `Dashboard web (index1.html)`

La decisión de riego se toma siempre en el ESP32; la página web es solo de consulta.

## Estructura de carpetas y archivos

### `Source code/` (Código fuente operativo)
- **`siram_iot.ino`**: firmware para ESP32 DevKitC V4. Lee los sensores cada 2,5 s (capacitivo v2.0 calibrado entre `3133` y `973`, flotador ZP4510 y DHT11) y controla el riego por dosis: activa bajo `40 %`, corta en `55 %` o a los 15 s, pausa de 20 min entre riegos, máximo 4 riegos en 24 h. Incluye arranque suave de la bomba por PWM, detección de reinicio por caída de voltaje, indicación con LED RGB y envío HTTPS con la bomba apagada.
- **`secrets.example.h`**: plantilla de credenciales. Se copia como `secrets.h` (excluido del repositorio) y se completa localmente.
- **`schema.sql`**: esquema PostgreSQL para Supabase con Row Level Security (RLS), autenticación del dispositivo mediante token cifrado con `bcrypt` en la función RPC `insertar_lectura()`, agregación histórica por intervalos (`lecturas_resumen`) y publicación *Realtime*. El token de ejemplo (`MI_TOKEN_SECRETO_LARGO`) debe reemplazarse antes de ejecutarlo.
- **`index1.html`**: dashboard web responsivo de solo lectura con actualización en tiempo real, alertas de tanque vacío, falla del DHT11 o desconexión (`> 90 s`), gráficas históricas (`1 h`, `6 h`, `24 h`, `7 días`) y registro de las últimas 20 lecturas.

### Documentación de versiones
- **`Programa_principal V1.0.md` – `VFINAL.md`**: evolución del firmware del ESP32, desde la lectura básica de sensores hasta la versión final conectada a la nube.
- **`URL MIT APP V1.0.md` – `VFINAL.md`**: evolución de la interfaz de monitoreo, desde la propuesta en MIT App Inventor hasta el dashboard web en GitHub Pages.

## Seguridad
- `secrets.h` (Wi-Fi y token del dispositivo) nunca se publica.
- La clave *publishable* de Supabase que aparece en `index1.html` es pública por diseño: las políticas RLS solo permiten leer las lecturas. Escribir requiere el token del dispositivo.
