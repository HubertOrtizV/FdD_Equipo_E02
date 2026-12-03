# Programa Principal - Versión Final (`siram_iot.ino`)

## Descripción general
Firmware definitivo del sistema **SIRAM-IoT** ejecutado en el microcontrolador **ESP32 DevKitC V4**. Opera de forma 100 % autónoma local (mantiene el riego automático incluso sin conexión a internet) y sincroniza telemetría en tiempo real con Supabase.

## Parámetros operativos finales
- **Frecuencia de muestreo:** Cada 2,5 s (promedio de 16 muestras ADC de 12 bits).
- **Calibración de suelo:** Seco = 3133 (0 %) | Mojado = 973 (100 %).
- **Histéresis y dosificación:** Activa riego < 40 %; corta al llegar a 55 % o tras 15 s máximos por dosis; pausa de estabilización entre riegos; límite de 4 riegos/24 h; espera inicial de 1 min al encender.
- **Seguridad de red:** Envíos HTTPS ejecutados únicamente con la bomba apagada; autenticación por token cifrado con `bcrypt`.

## Código fuente completo
El archivo fuente ejecutable se encuentra en la carpeta `Source code/siram_iot.ino`.