# Programa Principal - Versión 2.0 (Calibración y control autónomo por histéresis)

## Descripción del avance
Incorpora el filtrado digital mediante promedio de 16 muestras consecutivas del ADC de 12 bits y la calibración lineal de dos puntos del sensor capacitivo (3133 al aire seco = 0 %; 973 sumergido en agua = 100 %). Implementa la lógica de riego autónomo por dosis mediante MOSFET IRLZ44N (GPIO 18) con activación bajo 40 %, corte al alcanzar 55 % o dosis máxima de 15 segundos, y bloqueo prioritario ante tanque vacío.

## Mejoras respecto a V1.0
- Eliminación de falsos disparos por ruido en el sensor capacitivo.
- Protección hidráulica contra operación en seco de la microbomba.