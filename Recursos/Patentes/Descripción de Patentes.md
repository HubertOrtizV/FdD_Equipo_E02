# Cuadros Técnicos de las Patentes del Proyecto

Este documento presenta los cuadros técnicos de las patentes identificadas para el proyecto.

---

## Cuadro Técnico de la Patente 01

| Componente | Detalle |
| :--- | :--- |
| **Título** | Sistema y método para el monitoreo y gestión de jardines |
| **Título Original** | System and method for garden monitoring and management |
| **Código** | `US20150164009A1` |
| **Enlace de consulta** | [Google Patents - US20150164009A1](https://patents.google.com/patent/US20150164009A1/en) |
| **Descripción / Resumen** | Este sistema automatizado de monitoreo y cuidado de plantas integra múltiples sensores distribuidos en el suelo que miden humedad, temperatura, pH e intensidad lumínica, transmitiendo las lecturas de forma inalámbrica (Wi-Fi, Zigbee o RF) a través de un enrutador hacia un servidor web o local. El servidor procesa estos datos comparándolos con una base de datos hortícola que contiene los rangos óptimos de cultivo, y controla temporizadores inteligentes encargados de activar sistemas de riego, fertilización, temperatura e iluminación. Asimismo, el sistema incorpora acceso remoto mediante teléfonos inteligentes o computadoras, integración con servicios meteorológicos y restricciones hídricas municipales, envío de alertas ante valores críticos y un modo de aprendizaje que almacena el historial operativo para continuar el mantenimiento de las plantas sin necesidad de mantener los sensores instalados de forma permanente. |
| **Aporte** | El aporte principal de esta patente radica en su arquitectura de telemetría IoT y gestión centralizada en la nube, donde las lecturas de humedad del suelo y temperatura ambiental se contrastan contra umbrales predefinidos para automatizar el riego y notificar al usuario de forma remota. Este enfoque respalda directamente la lógica de control con histéresis de humedad, la visualización de datos vía Wi-Fi y la generación de alertas de SIRAM-IoT para optimizar el cuidado de espacios verdes y huertos urbanos. |
<img width="711" height="432" alt="Captura de pantalla 2026-12-01 153932" src="https://github.com/user-attachments/assets/d6e82dad-f233-4818-84f2-3471e7c35e14" />

---

## Cuadro Técnico de la Patente 02

| Componente | Detalle |
| :--- | :--- |
| **Título** | Método y sistema para la reducción de la escorrentía de riego |
| **Título Original** | Method and system for reduction of irrigation runoff |
| **Código** | `US9955636B2` |
| **Enlace de consulta** | [Google Patents - US9955636B2](https://patents.google.com/patent/US9955636B2/en) |
| **Descripción / Resumen** | Este sistema de mitigación de escorrentía comprende una red de riego con salidas de agua acopladas a electroválvulas y relés, un sensor de flujo (de rueda de paletas, flotador o conductividad) ubicado en el límite o drenaje de la zona irrigada, y un controlador conectado a ambos elementos. Durante el funcionamiento, el sensor monitorea continuamente el flujo de agua excedente que atraviesa el límite del área de cultivo; cuando este caudal supera un primer umbral predefinido, el controlador interrumpe la corriente eléctrica hacia la electroválvula para pausar el riego y permitir la infiltración gradual en el suelo. Una vez que el flujo desciende por debajo de un segundo umbral inferior, el sistema reanuda el ciclo mediante un patrón intermitente de riego-pausa-riego hasta completar el tiempo programado. |
| **Aporte** | Esta patente aporta al proyecto el control hidráulico basado en retroalimentación de flujo y ciclos intermitentes con tiempos de seguridad para evitar el desperdicio de agua y el encharcamiento por saturación del sustrato. Además, valida la integración conjunta de sensores de nivel/flotador, caudalímetros y actuadores electromecánicos (electroválvula normalmente cerrada) como mecanismo de protección activa, reforzando la eficiencia hídrica y el temporizador de seguridad de 15 segundos implementados en SIRAM-IoT. |
<img width="722" height="427" alt="Captura de pantalla 2026-12-01 153956" src="https://github.com/user-attachments/assets/7fd78d82-d8e7-4506-9e51-cbcf5c3f60ef" />

---

## Cuadro Técnico de la Patente 03

| Componente | Detalle |
| :--- | :--- |
| **Título** | Sistema de riego con ajuste estacional basado en la humedad del suelo |
| **Título Original** | Irrigation system with soil moisture based seasonal watering adjustment |
| **Código** | `US8660705B2` |
| **Enlace de consulta** | [Google Patents - US8660705B2](https://patents.google.com/patent/US8660705B2/en) |
| **Descripción / Resumen** | Este sistema consiste en un controlador de riego modular conectado a una unidad de control de humedad del suelo y a al menos un sensor de humedad (con soporte opcional para sensores de temperatura de suelo o aire). La unidad de control procesa las señales recibidas del sensor mediante un microcontrolador para calcular el requerimiento hídrico real del terreno y modifica automáticamente el porcentaje de ajuste estacional de los tiempos de riego sin interrumpir abruptamente el circuito de las válvulas. Asimismo, incluye un puente H basado en transistores MOSFET para alternar la polaridad de lectura en sensores resistivos y evitar la corrosión galvánica, además de incorporar ventanas programables de restricción hídrica y respaldo energético mediante batería para conservar la programación ante cortes eléctricos. |
| **Aporte** | Esta patente contribuye al proyecto mediante la modulación dinámica de la duración del riego a partir de mediciones reales de humedad del suelo y temperatura, evitando tanto el estrés hídrico como el sobre-riego en las plantas. Asimismo, ofrece una referencia clave sobre la separación modular entre la etapa de control electrónico de bajo voltaje y la etapa de potencia que acciona las electroválvulas, fortaleciendo el diseño de aislamiento entre la zona seca y la zona hidráulica de SIRAM-IoT. |
<img width="672" height="436" alt="Captura de pantalla 2026-12-01 153947" src="https://github.com/user-attachments/assets/975b29ff-d8ae-4839-b91a-ea57aa2b70f7" />

```[cite: 1, 2, 5, 43, 45, 46, 47, 51, 53, 54, 56, 57, 60, 66, 67, 68, 69, 70, 71, 75, 76, 77, 78, 80]

¿Deseas que también redacte la sección de **Estado del Arte / Antecedentes** para el `README.md` principal conectando estas tres patentes directamente con los objetivos de tu repositorio?
