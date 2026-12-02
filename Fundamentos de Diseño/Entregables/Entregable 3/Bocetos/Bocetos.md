[3. [Entregable trabajado].md](https://github.com/user-attachments/files/35724176/3.Entregable.trabajado.md)

Esquemático:

[Esquemático_V_final.pdf](https://github.com/user-attachments/files/35005650/Esquematico_V_final.pdf)

link easyEDA: https://u.easyeda.com/join?type=project&key=7cbdc42df59c100e8584e8a7d1506060&inviter=bdb1bc3185124417a93afff754232749

Link Onshape: https://cad.onshape.com/documents/8ed5a188a47850cbd1e4c966/w/6933630c4da796c3bbd0890d/e/ec19571e118f8e3eab030876


# Bocetos de los Conceptos de Solución - SIRAM-IoT V2

> **Curso:** Fundamentos de Diseño  
> **Proyecto:** Sistema Inteligente de Riego Automatizado y Monitoreo para Espacios Verdes Urbanos (SIRAM-IoT V2)  
> **Concepto Seleccionado:** Concepto 2 (Caja única PETG de 180x200x175 mm con compartimento electrónico y tanque trasero).

---

## 7. Bocetos Actualizados (Heredados de la Matriz Morfológica)

En esta sección se presentan los bocetos actualizados al 100% que corresponden al concepto óptimo de nuestro sistema de riego inteligente, cumpliendo con las tres vistas externas y la vista interior requeridas por la rúbrica del curso.

### 7.1. Vistas Externas del Sistema (Mínimo 3 Vistas)

*   **Vista 1: Vista Isométrica / General Externa**
    *   *Descripción:* Muestra el conjunto completo del sistema interconectado, visualizando la jardinera (con sustrato y plantas), la caja única de control SIRAM-IoT V2 con su techo fijo, interruptor, LED RGB y el tanque trasero con su tapón de recarga D52.
    *   *<img width="1504" height="1144" alt="image" src="https://github.com/user-attachments/assets/28225d3a-1b7c-48ae-a5c6-7053781ce1e6" />
*

*   **Vista 2: Vista Superior o Planta**
    *   *Descripción:* Permite apreciar la distribución espacial superior, el ancho y fondo total de la jardinera, la disposición de los goteros de riego y la ubicación de la tapa del tanque con el acceso de recarga.
    *   *<img width="1540" height="1132" alt="image" src="https://github.com/user-attachments/assets/8aa876b6-5433-4785-a555-82b585051d63" />

*

*   **Vista 3: Vista Frontal / Lateral del Sistema**
    *   *Descripción:* Muestra las dimensiones principales de altura y ancho, el panel frontal con la tapa atornillada y los prensaestopas de entrada de alimentación y sensores.
    *   *<img width="1518" height="1147" alt="image" src="https://github.com/user-attachments/assets/f5eea5c1-7f63-47d8-a496-46bde1a9985b" />

*

---

### 7.2. Vista Interior a Color

*   **Vista Interior Detallada:**
    *   *Descripción:* Muestra la distribución interna de la caja única de PETG de acuerdo con el modelado en Onshape y el código FeatureScript. Se observa claramente el tabique estanco, la placa perforada vertical con el ESP32, el sensor DHT11, el MOSFET, la microbomba sumergible en el tanque trasero y el flotador magnético vertical montado en su ménsula.
    *   *(Aquí insertas tu imagen o enlace del boceto interior a color)*

---

## 7.3. Lista de Despiece y Componentes Clave

| Ítem | Componente / Pieza | Descripción Técnica (Matriz Morfológica) |
| :---: | :--- | :--- |
| **1** | Plantas y Sustrato | Jardineras urbanas con sistema de riego por goteo optimizado[cite: 74]. |
| **2** | Sensor Capacitivo | Sonda de humedad de suelo anticorrosiva conectada por la pared lateral derecha[cite: 20, 74]. |
| **3** | Tanque de Agua Trasero | Reservorio integrado en la misma caja con autonomía hídrica[cite: 44, 74]. |
| **4** | Flotador Magnético | Sensor de nivel vertical instalado en el tabique interno del tanque[cite: 20, 74]. |
| **5** | Microbomba Sumergible | Bomba de 5V DC encargada de impulsar el caudal hacia los goteros[cite: 20, 74]. |
| **6** | Compartimento Electrónico | Zona estanca de 60 mm con la placa vertical y microcontrolador ESP32[cite: 20, 74]. |
| **7** | Sensor DHT11 | Módulo de temperatura y humedad ambiental ubicado en la rejilla lateral[cite: 20, 74]. |
| **8** | LED RGB e Interruptor | Elementos de interfaz local ubicados en el techo fijo superior de la caja[cite: 20, 74]. |
| **9** | Tapa con Recarga D52 | Acceso superior para el llenado del tanque con tapón naranja[cite: 12, 20]. |
| **10**| Dashboard en la Nube | Visualización y control remoto de telemetría mediante Wi-Fi (Blynk/Ubidots)[cite: 74]. |
