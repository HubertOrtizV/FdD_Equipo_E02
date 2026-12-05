# Programa Principal - Versión Final (`siram_iot.ino`)

## Descripción general
Firmware definitivo del sistema **SIRAM-IoT** ejecutado en el microcontrolador **ESP32 DevKitC V4**. Opera de forma autónoma local (mantiene el riego automático incluso sin conexión a internet) y sincroniza la telemetría con Supabase.

## Asignación de pines
| Componente | GPIO |
|---|---|
| Sensor DHT11 (DATA) | 4 |
| Sensor capacitivo de humedad v2.0 (salida analógica, ADC1) | 34 |
| Flotador ZP4510 (INPUT_PULLUP, contacto a GND) | 17 |
| Compuerta del MOSFET IRLZ44N (microbomba) | 18 |
| LED RGB: rojo / verde / azul | 19 / 21 / 22 |

## Parámetros operativos finales
- **Muestreo:** cada 2,5 s; humedad del suelo como promedio de 16 muestras del ADC de 12 bits.
- **Calibración del suelo:** seco = 3133 (0 %) | sumergido en agua = 973 (100 %).
- **Control de riego por dosis:**
  - Activa el riego cuando la humedad es menor que 40 % y el tanque tiene agua.
  - Corta la dosis al llegar a 55 %, a los 15 s o si el tanque se vacía.
  - Pausa de 20 min entre riegos para que el agua llegue al sensor.
  - Máximo 4 riegos cada 24 h (protección ante falla del sensor).
  - Primer riego posible 1 min después de encender.
- **Arranque suave de la bomba:** PWM de 30 % a 100 % en 0,6 s para reducir el pico de corriente del motor.
- **Detección de caída de voltaje (brownout):** si el ESP32 se reinició por falta de voltaje, espera 5 min antes de regar para evitar un ciclo de reinicios.
- **Indicación local (LED RGB):** verde = normal, azul = regando, rojo = tanque vacío, amarillo = sin Wi-Fi, magenta = falla del DHT11.
- **Comunicación:** envío por HTTPS a la función `insertar_lectura` de Supabase cada 30 s y en cada cambio de estado de la bomba, siempre con la bomba apagada. Autenticación del dispositivo con token verificado con `bcrypt`.

## Compilación
1. Arduino IDE con el paquete de placas **esp32** (Espressif), placa *ESP32 Dev Module*.
2. Librerías: *DHT sensor library* y *Adafruit Unified Sensor* (Adafruit), *ArduinoJson* v7 (Benoit Blanchon).
3. Copiar `secrets.example.h` como `secrets.h` en la misma carpeta y completar Wi-Fi, URL y clave publishable de Supabase, y el token del dispositivo. `secrets.h` **no se sube** al repositorio.

## Código fuente completo
`Source code/siram_iot.ino`
