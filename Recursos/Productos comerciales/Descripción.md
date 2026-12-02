# Cuadros Técnicos de los Productos Comerciales del Proyecto

Este documento presenta los cuadros técnicos de los productos comerciales identificados para el proyecto.

---

## Cuadro Técnico del Producto Comercial 01

| Componente | Detalle |
| :--- | :--- |
| **Nombre Comercial** | Rachio 3 Smart Sprinkler Controller |
| **Nombre Técnico** | Dispositivo de riego automatizado que se conecta al Wi-Fi y ajusta el agua según el clima local |
| **Enlace de consulta** | [Rachio - Rachio 3](https://rachio.com/products/rachio-3) |
| **Descripción / Resumen** | Controlador de riego inteligente disponible en versiones de 4, 8 o 16 zonas que automatiza la apertura y cierre de electroválvulas solenoides de 24 VAC desde una aplicación móvil. Incorpora conectividad Wi-Fi de doble banda (2,4 GHz y 5 GHz), carcasa resistente a la intemperie (polímero ABS/policarbonato o gabinete NEMA 3R), soporte opcional para medidor de flujo inalámbrico por pulsos/ultrasonido y sondas de lluvia o humedad del suelo. Crea horarios según el perfil del jardín y los ajusta dinámicamente mediante telemetría meteorológica en la nube (precipitación, viento, radiación UV y congelamiento). |
| **Aporte** | Este producto comercial sirve como referencia arquitectónica para la conectividad Wi-Fi en 2,4 GHz, la gestión remota desde dispositivos móviles y la integración de datos ambientales en la decisión de riego. Asimismo, evidencia la necesidad de contar con una alternativa compacta, económica y autónoma en 5 V DC para huertos urbanos y espacios reducidos, donde un controlador multizona industrial de 24 VAC resulta sobredimensionado. |
<img width="647" height="507" alt="Captura de pantalla 2026-12-01 234915" src="https://github.com/user-attachments/assets/f4ce2176-a677-4fcb-9e42-2681912f0f45" />

---

## Cuadro Técnico del Producto Comercial 02

| Componente | Detalle |
| :--- | :--- |
| **Nombre Comercial** | Sense Home Energy Monitor |
| **Nombre Técnico** | Dispositivo inteligente que se instala en el panel eléctrico de una casa para medir el consumo de electricidad en tiempo real |
| **Enlace de consulta** | [Sense - Home Energy Monitor](https://sense.com/) |
| **Descripción / Resumen** | Sistema de monitoreo energético doméstico instalado en el tablero eléctrico que utiliza dos sensores de corriente de núcleo dividido (hasta 200 A) y captación de voltaje de fase (120 V / 240 V) con muestreo analógico-digital a 1 MHz. Integra un procesador digital de señales (DSP) de arquitectura ARM y conectividad Wi-Fi dentro de una carcasa de policarbonato ignífugo, empleando algoritmos de aprendizaje automático para desagregar el consumo por equipo, detectar cargas en espera y visualizar métricas eléctricas en tiempo real desde una aplicación móvil. |
| **Aporte** | Aporta el enfoque de cuantificación y trazabilidad del consumo energético en tiempo real dentro del prototipo. En SIRAM-IoT, este principio se traduce en el registro continuo de los tiempos de activación de la microbomba de 5 V y los ciclos diarios de riego (máximo 4 cada 24 h), permitiendo evaluar la eficiencia energética junto con el ahorro hídrico (ODS 7 y ODS 12). |
<img width="837" height="592" alt="Captura de pantalla 2026-12-01 234923" src="https://github.com/user-attachments/assets/7ab53daf-8923-4da7-bad9-0d87e0780eef" />

---

## Cuadro Técnico del Producto Comercial 03

| Componente | Detalle |
| :--- | :--- |
| **Nombre Comercial** | Phyn Plus Smart Water Assistant |
| **Nombre Técnico** | Sistema inteligente de monitoreo de agua y detección de fugas para todo el hogar |
| **Enlace de consulta** | [Phyn - Phyn Plus Smart Water Assistant](https://phyn.com/products/phyn-plus-smart-water-assistant-shutoff-v2) |
| **Descripción / Resumen** | Asistente mecatrónico instalado en la tubería matriz que incorpora un sensor ultrasónico de presión de alta definición (muestreo a 240 Hz), un sensor térmico del fluido y un sensor de flujo hídrico dentro de un cuerpo de latón sin plomo con cubierta exterior IP55/NEMA 3R y conectividad Wi-Fi. Procesa continuamente los patrones hidráulicos para identificar microfugas o roturas, enviar alertas al usuario y accionar una electroválvula motorizada de corte automático para evitar desperdicios e inundaciones. |
| **Aporte** | Este dispositivo fundamenta los mecanismos activos de seguridad hidráulica y protección contra fallos de SIRAM-IoT. Inspira directamente el aislamiento físico entre el compartimento electrónico y la zona hidráulica, la detección de nivel crítico mediante flotador magnético (ZP4510) para bloquear la bomba en seco y el corte automático por temporizador de seguridad (15 s) para prevenir desbordamientos y desperdicio de agua. |

<img width="647" height="507" alt="Captura de pantalla 2026-12-01 234915" src="https://github.com/user-attachments/assets/6d92a557-b1f7-4222-920a-9c8e3a153564" />
