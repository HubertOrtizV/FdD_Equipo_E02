# Interfaz Web de Monitoreo - Versión Final (SIRAM-IoT)

## Enlace de acceso en producción
- **Dashboard Web (GitHub Pages):** https://aldayervargas.github.io/SIRAM-IoT/

## Características de la versión final
- **Monitoreo en tiempo real:** Indicador de conexión en vivo (`En vivo` / `Dispositivo desconectado` tras 90 s sin datos) y alertas automáticas de tanque vacío o falla del DHT11.
- **Vistas integradas:** Estado general de la maceta con medidor semicircular, 4 tarjetas individuales de sensores/actuador (DHT11, capacitivo v2.0 con lectura ADC, flotador ZP4510 y microbomba), gráficas históricas interactivas y tabla de las últimas 20 lecturas.
- **Seguridad:** Interfaz de solo lectura (`SELECT` mediante RLS en Supabase); el control de riego permanece protegido exclusivamente en el ESP32.