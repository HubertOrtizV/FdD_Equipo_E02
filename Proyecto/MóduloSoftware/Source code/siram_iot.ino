// =====================================================================
// SIRAM-IoT · Sistema de Riego Automatizado
// Placa: ESP32 DevKitC V4 (ESP32-WROOM-32D)
//
// Librerías (Arduino IDE > Library Manager):
//   - "DHT sensor library" de Adafruit (+ "Adafruit Unified Sensor")
//   - "ArduinoJson" de Benoit Blanchon (versión 7.x)
// Core: "esp32" de Espressif (Boards Manager), versión 2.x o 3.x
//
// Funcionamiento:
//   - Lee sensores cada 2.5 s.
//   - Decide el riego localmente (funciona aunque no haya internet).
//   - Envía una lectura a Supabase cada 30 s y cada vez que la bomba
//     cambia de estado.
//   - La bomba NUNCA queda encendida durante un envío HTTP: se envía
//     antes de encenderla y después de apagarla.
// =====================================================================

#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <DHT.h>
#include <ArduinoJson.h>
#include "secrets.h"
#include <esp_system.h>   // esp_reset_reason()

// ------------------------- Pines (según esquemático) -----------------
constexpr uint8_t PIN_DHT       = 4;
constexpr uint8_t PIN_SUELO     = 34;   // ADC1, solo entrada
constexpr uint8_t PIN_FLOTADOR  = 17;   // INPUT_PULLUP, contacto a GND
constexpr uint8_t PIN_BOMBA     = 18;   // Gate del IRLZ44N
constexpr uint8_t PIN_LED_R     = 19;
constexpr uint8_t PIN_LED_G     = 21;
constexpr uint8_t PIN_LED_B     = 22;

// ------------------------- Calibración (AJUSTAR) ---------------------
// Mide el valor crudo con el sensor al aire (seco) y en un vaso de agua
// (mojado). Mira el Monitor Serie: imprime "suelo_raw".
constexpr int SUELO_RAW_SECO   = 3133;   // calibrado: sensor al aire
constexpr int SUELO_RAW_MOJADO = 973;    // calibrado: sensor en agua

// Flotador ZP4510: pon true si el contacto se CIERRA cuando hay agua
// (flotador arriba). Si se cierra cuando el tanque está vacío, pon false.
constexpr bool FLOTADOR_CERRADO_SIGNIFICA_AGUA = false;  // calibrado: LOW = tanque vacio

// ------------------------- Lógica de riego ---------------------------
// Pensado para macetas grandes (3-4 plantas). El riego se hace por DOSIS:
// la bomba funciona un tiempo fijo y luego se espera a que el agua baje
// hasta el sensor antes de volver a medir (en tierra profunda tarda minutos).
// UMBRALES: recalibrar midiendo en la tierra real de la maceta (ver notas).
constexpr float    UMBRAL_REGAR_PCT   = 40.0f;    // regar si baja de esto
constexpr float    UMBRAL_PARAR_PCT   = 55.0f;    // cortar la dosis si ya llegó aquí
constexpr uint32_t BOMBA_MAX_MS       = 15000;    // DOSIS por riego (ajustar con el caudal medido)
constexpr uint32_t PAUSA_ENTRE_RIEGOS = 20UL * 60UL * 1000UL;  // 20 min para que el agua se distribuya
constexpr uint8_t  MAX_RIEGOS_24H     = 4;        // límite de seguridad anti-inundación
constexpr uint32_t ESPERA_INICIAL_MS  = 60000;    // primer riego posible 1 min tras encender
constexpr uint32_t ESPERA_TRAS_CAIDA  = 300000;   // 5 min si el arranque anterior fue por caída de voltaje
constexpr uint32_t RAMPA_BOMBA_MS     = 600;      // arranque suave: reduce el pico de corriente

// ------------------------- Tiempos -----------------------------------
constexpr uint32_t PERIODO_LECTURA_MS = 2500;     // DHT11: mínimo 1 s
constexpr uint32_t PERIODO_ENVIO_MS   = 30000;
constexpr uint32_t REINTENTO_WIFI_MS  = 10000;
constexpr uint16_t HTTP_TIMEOUT_MS    = 6000;

// ---------------------------------------------------------------------
DHT dht(PIN_DHT, DHT11);

struct Lectura {
  float temperatura   = NAN;
  float humedadAire   = NAN;
  int   sueloRaw      = -1;
  float sueloPct      = NAN;
  bool  hayAgua       = false;
  bool  dhtOk         = false;
  bool  valida        = false;   // true tras la primera lectura completa
};

Lectura  lectura;
bool     bombaEncendida    = false;
uint32_t bombaInicioMs     = 0;
uint32_t ultimaParadaMs    = 0;
uint32_t ultimaLecturaMs   = 0;
uint32_t ultimoEnvioMs     = 0;
uint32_t ultimoIntentoWifi = 0;
bool     enviarAhora       = false;
bool     yaRego            = false;   // ¿hubo algún riego desde que encendió?
uint32_t esperaInicialMs   = ESPERA_INICIAL_MS;

bool enviarLectura();   // declaración adelantada

// ======================== Sensores ===================================
int leerSueloRaw() {
  // Promedio de 16 muestras para reducir ruido del ADC
  uint32_t suma = 0;
  for (int i = 0; i < 16; i++) {
    suma += analogRead(PIN_SUELO);
    delayMicroseconds(200);
  }
  return suma / 16;
}

float sueloRawAPorcentaje(int raw) {
  // Sensor capacitivo: más seco => valor más alto
  float pct = (float)(SUELO_RAW_SECO - raw) * 100.0f /
              (float)(SUELO_RAW_SECO - SUELO_RAW_MOJADO);
  return constrain(pct, 0.0f, 100.0f);
}

bool leerHayAgua() {
  // Con INPUT_PULLUP: contacto cerrado => LOW
  bool cerrado = (digitalRead(PIN_FLOTADOR) == LOW);
  return FLOTADOR_CERRADO_SIGNIFICA_AGUA ? cerrado : !cerrado;
}

void leerSensores() {
  float h = dht.readHumidity();
  float t = dht.readTemperature();
  lectura.dhtOk = !(isnan(h) || isnan(t));
  if (lectura.dhtOk) {
    lectura.humedadAire = h;
    lectura.temperatura = t;
  }
  // Si falla, se conserva el último valor válido pero se marca dhtOk=false
  // y se envía null a Supabase.

  lectura.sueloRaw = leerSueloRaw();
  lectura.sueloPct = sueloRawAPorcentaje(lectura.sueloRaw);
  lectura.hayAgua  = leerHayAgua();
  lectura.valida   = true;

  Serial.printf("T=%.1fC HR=%.0f%% suelo_raw=%d suelo=%.0f%% agua=%s bomba=%s dht=%s\n",
                lectura.temperatura, lectura.humedadAire, lectura.sueloRaw,
                lectura.sueloPct, lectura.hayAgua ? "SI" : "NO",
                bombaEncendida ? "ON" : "OFF", lectura.dhtOk ? "ok" : "ERROR");
}

// ======================== Actuadores =================================
void setLed(bool r, bool g, bool b) {
  digitalWrite(PIN_LED_R, r);
  digitalWrite(PIN_LED_G, g);
  digitalWrite(PIN_LED_B, b);
}

void actualizarLed() {
  if (!lectura.hayAgua)                setLed(1, 0, 0);  // Rojo: tanque vacío
  else if (bombaEncendida)             setLed(0, 0, 1);  // Azul: regando
  else if (WiFi.status() != WL_CONNECTED) setLed(1, 1, 0); // Amarillo: sin WiFi
  else if (!lectura.dhtOk)             setLed(1, 0, 1);  // Magenta: falla DHT11
  else                                 setLed(0, 1, 0);  // Verde: todo OK
}

void encenderBomba() {
  if (bombaEncendida) return;
  // Registrar el inicio del riego ANTES de encender (el envío bloquea)
  bombaEncendida = true;
  enviarLectura();
  ultimoEnvioMs = millis();
  // Arranque suave con PWM: sube de 30 % a 100 % en RAMPA_BOMBA_MS.
  // Evita el pico de corriente que hace caer los 5 V y reinicia el ESP32.
  for (int duty = 77; duty <= 255; duty += 9) {
    analogWrite(PIN_BOMBA, duty);
    delay(RAMPA_BOMBA_MS / 20);
  }
  analogWrite(PIN_BOMBA, 255);
  bombaInicioMs = millis();
  Serial.println(">> Bomba ENCENDIDA");
}

void apagarBomba(const char* motivo) {
  if (!bombaEncendida) return;
  analogWrite(PIN_BOMBA, 0);             // primero apagar (seguridad)
  bombaEncendida = false;
  ultimaParadaMs = millis();
  yaRego = true;
  Serial.printf(">> Bomba APAGADA (%s)\n", motivo);
  enviarAhora = true;                    // el envío se hace en loop()
}

// Historial de los últimos riegos para limitar cuántos se hacen en 24 h
uint32_t historialRiegos[MAX_RIEGOS_24H];
uint8_t  riegosRegistrados = 0;
uint8_t  indiceRiego       = 0;

void registrarRiego() {
  historialRiegos[indiceRiego] = millis();
  indiceRiego = (indiceRiego + 1) % MAX_RIEGOS_24H;
  if (riegosRegistrados < MAX_RIEGOS_24H) riegosRegistrados++;
}

uint8_t riegosUltimas24h() {
  const uint32_t DIA_MS = 24UL * 3600UL * 1000UL;
  uint32_t ahora = millis();
  uint8_t n = 0;
  for (uint8_t i = 0; i < riegosRegistrados; i++) {
    if (ahora - historialRiegos[i] < DIA_MS) n++;
  }
  return n;
}

void controlarRiego() {
  uint32_t ahora = millis();

  if (bombaEncendida) {
    if (!lectura.hayAgua)                          apagarBomba("sin agua");
    else if (lectura.sueloPct >= UMBRAL_PARAR_PCT) apagarBomba("humedad alcanzada");
    else if (ahora - bombaInicioMs >= BOMBA_MAX_MS) apagarBomba("tiempo maximo");
    return;
  }

  bool pausaCumplida = yaRego ? (ahora - ultimaParadaMs) >= PAUSA_ENTRE_RIEGOS
                              : ahora >= esperaInicialMs;
  if (lectura.valida && lectura.hayAgua && pausaCumplida &&
      lectura.sueloPct < UMBRAL_REGAR_PCT) {
    if (riegosUltimas24h() >= MAX_RIEGOS_24H) {
      static uint32_t ultimoAviso = 0;
      if (ahora - ultimoAviso > 600000UL) {
        ultimoAviso = ahora;
        Serial.println("!! Limite de riegos en 24 h alcanzado: revisar sensor o drenaje");
      }
      return;
    }
    registrarRiego();
    encenderBomba();
  }
}

// ======================== Red ========================================
void gestionarWifi() {
  if (WiFi.status() == WL_CONNECTED) return;
  uint32_t ahora = millis();
  if (ahora - ultimoIntentoWifi < REINTENTO_WIFI_MS) return;
  ultimoIntentoWifi = ahora;
  Serial.println("Conectando WiFi...");
  WiFi.disconnect();
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);   // no bloquea
}

bool enviarLectura() {
  if (WiFi.status() != WL_CONNECTED || !lectura.valida) return false;

  WiFiClientSecure cliente;
  cliente.setInsecure();   // HTTPS cifrado sin validar certificado (ver notas)

  HTTPClient http;
  String url = String(SUPABASE_URL) + "/rest/v1/rpc/insertar_lectura";
  if (!http.begin(cliente, url)) {
    Serial.println("HTTP: no se pudo iniciar");
    return false;
  }
  http.setTimeout(HTTP_TIMEOUT_MS);
  http.addHeader("Content-Type", "application/json");
  http.addHeader("apikey", SUPABASE_KEY);   // NO usar Authorization: Bearer

  JsonDocument doc;
  doc["p_dispositivo"] = DEVICE_ID;
  doc["p_token"]       = DEVICE_TOKEN;
  if (lectura.dhtOk) {
    doc["p_temperatura"]  = roundf(lectura.temperatura * 10) / 10.0f;
    doc["p_humedad_aire"] = roundf(lectura.humedadAire);
  } else {
    doc["p_temperatura"]  = nullptr;
    doc["p_humedad_aire"] = nullptr;
  }
  doc["p_suelo_raw"] = lectura.sueloRaw;
  doc["p_suelo_pct"] = roundf(lectura.sueloPct * 10) / 10.0f;
  doc["p_hay_agua"]  = lectura.hayAgua;
  doc["p_bomba"]     = bombaEncendida;

  String cuerpo;
  serializeJson(doc, cuerpo);

  int codigo = http.POST(cuerpo);
  bool ok = (codigo >= 200 && codigo < 300);
  if (ok) {
    Serial.printf("Supabase OK (%d)\n", codigo);
  } else {
    Serial.printf("Supabase ERROR %d: %s\n", codigo, http.getString().c_str());
  }
  http.end();
  return ok;
}

// ======================== setup / loop ===============================
void setup() {
  // Bomba apagada lo antes posible (R4 ya la mantiene apagada al arrancar)
  pinMode(PIN_BOMBA, OUTPUT);
  digitalWrite(PIN_BOMBA, LOW);

  Serial.begin(115200);
  delay(200);
  Serial.println("\n=== SIRAM-IoT ===");

  pinMode(PIN_LED_R, OUTPUT);
  pinMode(PIN_LED_G, OUTPUT);
  pinMode(PIN_LED_B, OUTPUT);
  pinMode(PIN_FLOTADOR, INPUT_PULLUP);

  analogReadResolution(12);                       // 0-4095
  analogSetPinAttenuation(PIN_SUELO, ADC_11db);   // rango ~0-3.1 V

  dht.begin();

  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(true);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  ultimoIntentoWifi = millis();

  // Si el reinicio anterior fue por caída de voltaje (típico al arrancar
  // la bomba con alimentación insuficiente), esperar más antes de regar
  // para no entrar en un ciclo de reinicios.
  if (esp_reset_reason() == ESP_RST_BROWNOUT) {
    esperaInicialMs = ESPERA_TRAS_CAIDA;
    Serial.println("!! El ESP32 se reinicio por CAIDA DE VOLTAJE (brownout).");
    Serial.println("!! Revisa la alimentacion de la bomba. Riego en pausa 5 min.");
  }
}

void loop() {
  uint32_t ahora = millis();

  gestionarWifi();

  if (ahora - ultimaLecturaMs >= PERIODO_LECTURA_MS) {
    ultimaLecturaMs = ahora;
    leerSensores();
    controlarRiego();
  }

  // Corte inmediato por tiempo máximo, aunque no toque leer sensores
  if (bombaEncendida && (millis() - bombaInicioMs >= BOMBA_MAX_MS)) {
    apagarBomba("tiempo maximo");
  }

  // Envíos solo con la bomba apagada (el POST puede tardar segundos)
  if (!bombaEncendida &&
      (enviarAhora || millis() - ultimoEnvioMs >= PERIODO_ENVIO_MS)) {
    enviarLectura();          // si falla, se reintenta en el próximo periodo
    ultimoEnvioMs = millis();
    enviarAhora = false;
  }

  actualizarLed();
}
