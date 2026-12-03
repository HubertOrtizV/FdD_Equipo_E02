# Interfaz de Monitoreo - Versión 3.0 (Suscripción Realtime y Gráficas)

## Descripción
Incorporación de suscripción en tiempo real mediante WebSockets (`supabase_realtime`) para actualizar las lecturas automáticamente sin recargar la página, junto con gráficas históricas agregadas por intervalos (`1 h`, `6 h`, `24 h`, `7 días`) mediante la función SQL `lecturas_resumen`.