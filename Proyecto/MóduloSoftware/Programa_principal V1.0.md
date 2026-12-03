# Programa Principal - Versión 1.0 (Lectura básica de sensores)

## Descripción del avance
Primera versión funcional del firmware desarrollada en Arduino IDE para la placa ESP32 DevKitC V4. Implementa la lectura inicial de los tres sensores del prototipo (sensor capacitivo de humedad de suelo en GPIO 34, flotador magnético ZP4510 en GPIO 17 con resistencia pull-up interna y sensor ambiental DHT11 en GPIO 4) con visualización de valores crudos por Monitor Serie cada 2,5 segundos.

## Limitaciones detectadas
- Las lecturas crudas del ADC presentaban fluctuaciones por ruido eléctrico.
- Aún no contaba con histéresis de riego ni conectividad Wi-Fi.