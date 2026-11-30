# Esquemático – SIRAM IoT

![Esquemático SIRAM IoT](Esquematico_SIRAM_IoT.png)

| Campo | Valor |
|---|---|
| Archivo | SIRAM-IoT_Esquematico_2026-10-25_23-06-38 |
| Esquemático | Schematic2 |
| Placa | EJEMPLO 2 |
| Dibujado por | Equipo 2 |
| Versión | V2 |
| Tamaño | A4 |
| Creado | 2026-10-27 |
| Actualizado | 2026-11-17 |
| Herramienta | EasyEDA |

---

## 1. ESP32 (ESP32-DevKitC-32D)

Microcontrolador principal del sistema.

| Pin | Señal / Red | Conectado a |
|---|---|---|
| J2-1 (3V3) | +3.3V | Alimentación de sensores |
| J2-5 (IO34) | HUM_SUELO | Sensor capacitivo de humedad |
| J2-14 (GND) | GND | Tierra |
| J2-19 (5V) | +5V | Alimentación principal |
| J3-1 (GND) | GND | Tierra |
| J3-3 (IO22) | LED_B | LED RGB – canal azul |
| J3-6 (IO21) | LED_G | LED RGB – canal verde |
| J3-8 (IO19) | LED_R | LED RGB – canal rojo |
| J3-9 (IO18) | CTRL_BOMBA | Compuerta del MOSFET (microbomba) |
| J3-11 (IO17) | NIVEL_AGUA | Flotador de nivel de agua |
| J3-13 (IO4) | DHT_DATA | Sensor DHT11 |

---

## 2. Sensor de Temperatura y Humedad (DHT11)

Conector: **BORNERA_DHT11**

| Pin | Conexión |
|---|---|
| 1 | +3.3V |
| 2 | DHT_DATA (IO4 del ESP32) |
| 3 | GND |

---

## 3. Etapa de Potencia – Microbomba

| Componente | Valor | Función |
|---|---|---|
| MOSFET | IRLZ44N | Interruptor de la microbomba, controlado por CTRL_BOMBA |
| R4 | 10 kΩ | Resistencia entre la compuerta (CTRL_BOMBA) y GND |
| Diodo | 1N5822 | Conectado en paralelo con la bomba, entre +5V y el drenador del MOSFET |
| MICROBOMBA (TERMINAL COPY) | — | Terminal de 2 pines para la bomba |

Conexiones:

- Terminal de la microbomba: pin 1 → +5V; pin 2 → drenador del MOSFET.
- Compuerta del MOSFET → CTRL_BOMBA (IO18).
- Fuente del MOSFET → GND.

---

## 4. Interfaz Visual – LED RGB

Componente: **LEDRGB** (4 pines)

| Pin LED | Resistencia | Señal |
|---|---|---|
| 4 | R3 – 220 Ω | LED_R (IO19) |
| 3 | — | GND |
| 2 | R2 – 220 Ω | LED_G (IO21) |
| 1 | R1 – 220 Ω | LED_B (IO22) |

---

## 5. Alimentación Principal (5V)

| Componente | Pin | Conexión |
|---|---|---|
| ENTRADA_5V (TERMINAL COPY) | 1 | Pin 1 del interruptor |
| ENTRADA_5V (TERMINAL COPY) | 2 | GND |
| INTERRUPTOR (SW_CORTE) | 1 | Pin 1 de ENTRADA_5V |
| INTERRUPTOR (SW_CORTE) | 2 | +5V |

---

## 6. Sensor Capacitivo de Humedad del Suelo

Conector: **BORNERA-CAPACITIVO**

| Pin | Conexión |
|---|---|
| 1 | HUM_SUELO (IO34 del ESP32) |
| 2 | +3.3V |
| 3 | GND |

---

## 7. Sensor de Nivel de Agua (Flotador)

Componente: **U1 – Flotador magnético de nivel de agua**

| Pin | Conexión |
|---|---|
| 1 | NIVEL_AGUA (IO17 del ESP32) |
| 2 | GND |

---

## Resumen de señales

| Señal | Pin ESP32 | Dispositivo |
|---|---|---|
| HUM_SUELO | IO34 | Sensor capacitivo de humedad |
| DHT_DATA | IO4 | DHT11 |
| NIVEL_AGUA | IO17 | Flotador |
| CTRL_BOMBA | IO18 | MOSFET IRLZ44N → microbomba |
| LED_R | IO19 | LED RGB (rojo) |
| LED_G | IO21 | LED RGB (verde) |
| LED_B | IO22 | LED RGB (azul) |
