# Programa Principal - Versión 3.0 (Integración IoT con Supabase e indicación RGB)

## Descripción del avance
Integra la conexión Wi-Fi (2,4 GHz) no bloqueante y el envío de telemetría en formato JSON por HTTPS hacia la base de datos PostgreSQL en Supabase mediante la función RPC `insertar_lectura` cada 30 segundos y en cada cambio de estado de la bomba. Añade el semáforo de diagnóstico local mediante LED RGB (verde, azul, rojo, amarillo y magenta) y el límite de seguridad de máximo 4 riegos en 24 horas.

## Mejoras respecto a V2.0
- Desacoplamiento de los envíos HTTP respecto al encendido de la bomba para evitar retardos en el corte de 15 segundos.
- Separación de credenciales en el archivo privado `secrets.h`.