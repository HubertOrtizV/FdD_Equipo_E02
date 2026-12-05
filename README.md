# FdD_Equipo_E02 — Proyecto SIRAM-IoT
### Carrera de Ingeniería Industrial e Informática  
**Universidad Peruana Cayetano Heredia**

---

## 🌍 Sobre Nosotros
Somos el **Equipo 02** del curso **Fundamentos de Diseño 2026-2**, conformado por estudiantes de las carreras de Ingeniería Industrial e Informática.  
Nuestro propósito es aplicar la metodología de diseño en ingeniería para desarrollar soluciones tecnológicas con impacto social, ambiental y económico, enfocadas en la gestión eficiente del agua y la energía en entornos urbanos.

<p align="center">
  <img src="/Recursos/Imágenes/foto_grupal.jpg" width="800" alt="Fotografía del Equipo 02" />
  <br>
  <em>Figura 1. Fotografía del Equipo 02</em>
</p>

---

## 👥 Integrantes del Equipo

| Foto | Nombre | Rol | Intereses | Correo |
|------|--------|-----|-----------|--------|
| <img src="/Recursos/Imágenes/Hubert.jpg" width="90"/> | **Ortiz Villegas, Hubert Hernando** | Líder del equipo | Innovación social, sostenibilidad | hubert.ortiz@upch.pe |
| <img src="/Recursos/Imágenes/Alimer.jpg" width="90"/> | **Venegas Cartolin, Alimer** | Responsable de investigación | Gestión ambiental, desarrollo comunitario | alimer.venegas@upch.pe |
| <img src="/Recursos/Imágenes/Juan.jpg" width="90"/> | **Rios Villar, Juan de Dios** | Diseñador de prototipo | Diseño de prototipos, creatividad aplicada | juan.rios@upch.pe |
| <img src="/Recursos/Imágenes/stefani.jpg" width="90"/> | **Magallanes Levano, Stefani Xiomara** | Encargada de documentación | Comunicación científica, redacción técnica | stefani.magallanes@upch.pe |
| <img src="/Recursos/Imágenes/Aldayer.jpeg" width="90"/> | **Vargas Moreno, Aldayer Pablo** | Programador y modelador | Programación, análisis de datos, simulación | aldayer.vargas@upch.pe |

---

## ¿Por qué este proyecto?
En una ciudad desértica como Lima, el agua potable es un recurso crítico que compite diariamente entre el abastecimiento humano y el riego de parques, jardines y huertos urbanos. Tradicionalmente, el riego se ejecuta por horarios fijos o intuición, sin medir la humedad real del suelo ni considerar las variables climáticas, lo que genera desperdicio hídrico y consumo eléctrico innecesario.

Como equipo, abordamos esta problemática diseñando **SIRAM-IoT** (*Sistema Inteligente de Riego Automatizado y Monitoreo para Espacios Verdes Urbanos*), un prototipo accesible capaz de medir en tiempo real las condiciones del sustrato y del ambiente para regar únicamente cuando la planta lo necesita.

---

## 🚨 Problemática
Lima Metropolitana es una de las capitales más grandes del mundo asentadas en un desierto, con precipitaciones inferiores a **15 mm anuales** (SENAMHI). Según reportes de Sunass y la Red de Estudios para el Desarrollo (REDES), el consumo doméstico de agua potable en Lima y Callao alcanzó los **134 litros por persona al día** en 2025 (por encima del estándar recomendado por la OMS), mientras cerca de **800 mil personas** aún carecen de acceso a agua potable y desagüe.

A pesar de esta escasez, los municipios emplean alrededor de **8 millones de m³ de agua potable al año** para regar más de **4 millones de m²** de áreas verdes (MINAM / SINIA). Este esquema tradicional genera una cadena causal negativa:

> **Riego manual por horarios fijos (sin monitoreo de humedad ni clima) → Sobre-riego y gasto energético innecesario en bombeo → Desperdicio hídrico, pérdida de nutrientes y escasez del recurso.**

---

## 🎯 Objetivos
Optimizar el uso del agua y el consumo energético en sistemas de riego de espacios verdes y huertos urbanos mediante el monitoreo continuo de las condiciones del sustrato y del entorno, automatizando la dosificación hídrica con telemetría IoT.

**Objetivos específicos:**
1. **Monitorear variables críticas:** Medir en tiempo real la humedad volumétrica del suelo (0%–100%), el nivel de agua del reservorio y la temperatura/humedad ambiental.
2. **Automatizar el riego por demanda:** Implementar un algoritmo de control con histéresis (activación con humedad < 40% y corte al alcanzar 55%) y un temporizador de seguridad de 15 segundos para evitar encharcamientos.
3. **Gestionar telemetría remota:** Transmitir los datos mediante Wi-Fi hacia un dashboard en la nube para visualizar indicadores históricos y emitir alertas locales y remotas ante niveles críticos de agua.

---

## 🌱 ODS en los que nos enfocamos

- **ODS 12: Producción y Consumo Responsables (Meta 12.2)**  
  Busca garantizar modalidades de consumo y producción sostenibles mediante la gestión eficiente de los recursos naturales. SIRAM-IoT evita el sobre-riego y reduce el desperdicio de agua potable al dosificar únicamente el volumen requerido por el sustrato.  
  <img src="/Recursos/Imágenes/ods12.png" width="90">

- **ODS 11: Ciudades y Comunidades Sostenibles (Meta 11.6)**  
  Busca reducir el impacto ambiental negativo de las ciudades. Al optimizar el riego de áreas verdes y huertos urbanos, se disminuye la presión sobre la red de agua potable destinada al consumo humano en zonas urbanas.  
  <img src="/Recursos/Imágenes/ods11.png" width="90">

- **ODS 7: Energía Asequible y no Contaminante (Meta 7.3)**  
  Busca mejorar la eficiencia energética. Al accionar la microbomba solo bajo demanda real y no por temporizadores rígidos, se reduce el tiempo de operación del actuador y se evita el consumo eléctrico innecesario.  
  <img src="/Recursos/Imágenes/ods7.png" width="90">

---

## 💡 Nuestra Propuesta: Arquitectura SIRAM-IoT
Tras evaluar tres conceptos de solución mediante una **Matriz de Pugh**, se seleccionó la arquitectura óptima del sistema, organizada en cuatro subsistemas integrados:

### 1. Subsistema Electrónico y de Sensado
* **Sensor capacitivo de humedad de suelo:** Evita la corrosión por electrólisis de los sensores resistivos y mide la capacitancia del sustrato de forma continua.
* **Flotador magnético de nivel:** Detecta el nivel crítico de agua en el reservorio para proteger la bomba contra el funcionamiento en seco.
* **Sensor ambiental DHT11:** para registrar las condiciones ambientales en el dashboard.
* 
### 2. Subsistema de Control y Procesamiento
* **Microcontrolador ESP32 con Wi-Fi nativo:** Procesa las señales analógicas/digitales, filtra el ruido de lectura y ejecuta la lógica de histéresis (40% – 55%) junto con un corte de seguridad de 15 segundos.
* **Indicador visual LED RGB:** Reporta localmente el estado operativo del sistema (humedad óptima, ciclo de riego activo o alerta de depósito vacío).

### 3. Subsistema Mecánico, Hidráulico y de Energía
* **Estructura impresa en 3D (PLA):** Carcasa compacta (≤ 18 × 20 × 17.8 cm) con juntas de silicona y prensaestopas para garantizar aislamiento frente a humedad y salpicaduras (grado IP54).
* **Reservorio y riego por goteo:** Depósito con capacidad útil de **2.5 a 3.0 litros** (autonomía aproximada de 7 días) impulsado por una microbomba sumergible de **1.0 – 1.2 L/min** conmutada electrónicamente mediante un **MOSFET**.
* **Alimentación:** Suministro regulado continuo de **5V DC** con protección mediante diodo *flyback*.

### 4. Telemetría y Software (¿Qué hacemos con la información?)
Los datos capturados por el microcontrolador se envían por **HTTP/HTTPS sobre Wi-Fi**, mediante solicitudes POST en formato **JSON**, a la API REST de **Supabase**. Ahí se guardan en una base de datos **PostgreSQL** en la nube. Esto permite al usuario:

* **Ver en tiempo real** la humedad del suelo, la temperatura y el estado de la bomba desde un dashboard web o móvil conectado a Supabase, que se actualiza al instante con Supabase Realtime.
* **Consultar el historial** de consumo de agua y tiempos de activación de la bomba con gráficas generadas a partir de los registros almacenados en la base de datos.
* **Recibir alertas inmediatas** cuando el tanque necesite recarga de agua. Recibir alertas inmediatas cuando el tanque necesita recarga: el LED RGB se pone rojo y el dashboard muestra el aviso «Tanque sin agua».
---

## 📐 Alcance
El proyecto abarca el diseño conceptual, modelado 3D, integración electrónica y validación de un prototipo funcional de bajo costo (**S/. 50.00 – S/. 100.00**) orientado a jardineras residenciales, huertos urbanos y espacios verdes municipales. El sistema es escalable a múltiples plantas mediante líneas de goteo y permite evaluar cuantitativamente la eficiencia hídrica comparando el consumo del riego tradicional frente al riego automatizado.

---

## ✅ Conclusiones y Reflexión
* **Integración multidisciplinaria:** La aplicación de herramientas de diseño sistemático (Lista de Exigencias, Caja Negra, Estructura de Funciones, Matrices Morfológicas y Matriz de Pugh) permitió seleccionar componentes confiables y económicos, descartando sensores propensos a corrosión o sistemas sobredimensionados.
* **Impacto sostenible:** Automatizar el riego en función de la humedad real del sustrato y las condiciones ambientales constituye una alternativa viable y replicable para reducir el desperdicio de agua potable y energía eléctrica en zonas urbanas áridas como Lima.

---

## 📚 Referencias

- Ezerskii, T. (2026). *Lima vive en el desierto, pero consume más agua de lo recomendado por la OMS: estos son los distritos que más y menos gastan*. Infobae.  
  https://www.infobae.com/peru/2026/02/10/lima-vive-en-el-desierto-pero-consume-mas-agua-de-lo-recomendado-por-la-oms-estos-son-los-distritos-que-mas-y-menos-gastan/

- Moustafa, A., Abdelwahab, O. M. M., Ricci, G. F., & Gentile, F. (2026). *Internet of Things-enabled smart irrigation systems for precision water management: A systematic review*. Agricultural Water Management, 333, 110615.  
  https://doi.org/10.1016/j.agwat.2026.110615

- Abdelmoneim, A. A., Al Kalaany, C. M., Dragonetti, G., Derardja, B., & Khadra, R. (2025). *Comparative Analysis of Soil Moisture- and Weather-Based Irrigation Scheduling for Drip-Irrigated Lettuce Using Low-Cost Internet of Things Capacitive Sensors*. Sensors, 25(5), 1568.  
  https://doi.org/10.3390/s25051568

- Kushwaha, Y. K., Joshi, A., Panigrahi, R. K., & Pandey, A. (2024). *Development of a smart irrigation monitoring system employing the wireless sensor network for agricultural water management*. Journal of Hydroinformatics, 26(12), 3224–3243.  
  https://doi.org/10.2166/hydro.2024.241

- Servicio Nacional de Meteorología e Hidrología del Perú (SENAMHI). *Climatología y precipitaciones en Lima Metropolitana*.  
  https://www.senamhi.gob.pe/?p=prensa&n=1129

- Ministerio del Ambiente (MINAM) / SINIA. *Huella Hídrica de Lima Metropolitana*.  
  https://sinia.minam.gob.pe/sites/default/files/archivos/public/docs/Huella-H%C3%ADdrica-Lima-Metropolitana.pdf

- Sánchez-Hermosilla, B. F. *Implementación de sistema IoT para telemetría y riego automático de sustrato para el cultivo de plantas* [Tesis, Universidad de Sevilla].  
  https://idus.us.es/server/api/core/bitstreams/ba8c1442-9d72-4b82-972d-1882a9d6c8aa/content

---

## 📌 Resumen Final
Este repositorio documenta el desarrollo integral del proyecto **SIRAM-IoT** elaborado por el **Equipo 02** de Fundamentos de Diseño (UPCH). A través de la integración de sensores capacitivos, control embebido con ESP32, riego por goteo y monitoreo en la nube, la propuesta ofrece una solución práctica, escalable y de bajo costo para optimizar el uso del agua y la energía en espacios verdes urbanos.
```[cite: 1, 2, 3, 4, 5, 16, 18, 19, 20, 21, 22, 23, 24, 26, 27, 28, 30, 33, 34, 41, 48, 51, 53, 57, 58, 59, 60].
