# Módulo de Software – SIRAM-IoT

Arquitectura de software y telemetría IoT del **Sistema Inteligente de Riego Automatizado y Monitoreo (SIRAM-IoT)**, desarrollado por el Equipo 02 (UPCH).

## Enlace de acceso al Dashboard Web
- **Plataforma en vivo:** https://aldayervargas.github.io/SIRAM-IoT/

## Estructura de carpetas y archivos

### `Source code/` (Código fuente operativo)
- **`siram_iot.ino`**: Firmware en C++ para ESP32 DevKitC V4. Ejecuta lectura filtrada de sensores cada 2,5 s (capacitivo v2.0 calibrado entre `3133` y `973`, flotador magnético ZP4510 y DHT11), control autónomo por histéresis (`< 40 %` activa / `55 %` corta, dosis máxima de 15 s, límite de 4 riegos/24 h), indicación local con LED RGB y envío HTTPS por JSON con la bomba apagada. *(Las credenciales privadas se gestionan localmente mediante `secrets.h`, excluido del repositorio por seguridad).*[cite: 91, 92]
- **`schema.sql`**: Esquema de base de datos PostgreSQL para Supabase con políticas Row Level Security (RLS), autenticación de dispositivo mediante token cifrado con `bcrypt` en la función RPC `insertar_lectura()`, agregación histórica por intervalos (`lecturas_resumen`) y suscripción *Realtime*[cite: 90].
- **`index1.html`**: Dashboard web responsivo de solo lectura con actualización en tiempo real vía WebSockets, alertas automáticas de tanque vacío o desconexión (`> 90 s`), gráficas históricas (`1 h`, `6 h`, `24 h`, `7 días`) y registro de las últimas 20 lecturas[cite: 93].

### Documentación de versiones
- **`Programa_principal V1.0.md` – `VFINAL.md`**: Evolución iterativa del firmware del ESP32 desde la lectura básica de sensores hasta la versión final conectada a la nube[cite: 104].
- **`URL MIT APP V1.0.md` – `VFINAL.md`**: Evolución de la interfaz de monitoreo hasta su despliegue web definitivo en GitHub Pages[cite: 104].
