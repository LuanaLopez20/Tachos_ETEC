#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>

const char* WIFI_SSID = "PEINE-2";
const char* WIFI_PASSWORD = "etecPeine2";

const char* PB_URL = "http://10.56.2.38:8090/api/collections/Tachos_ETEC/records/hye02kishd90wzc";

// Pines del sensor ultrasónico
const int PIN_TRIG = 26;
const int PIN_ECHO = 27;

// Calibración en cm (ajustá según el tamaño de tu tacho)
const float DIST_VACIO_CM = 50.0; // distancia de la tapa al fondo vacío
const float DIST_LLENO_CM = 5.0;  // distancia mínima (tacho lleno)

const unsigned long TIEMPO_ENVIO = 5000;
unsigned long ultimoEnvio = 0;

float leerDistanciaCm() {
  digitalWrite(PIN_TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(PIN_TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(PIN_TRIG, LOW);

  // Timeout de 30 ms (~5 metros máximo) para no trabar el loop
  long duracion = pulseIn(PIN_ECHO, HIGH, 30000);
  if (duracion == 0) {
    return -1.0; // sin lectura válida
  }

  return (duracion * 0.0343f) / 2.0f;
}

int leerPorcentaje() {
  float dist = leerDistanciaCm();
  if (dist < 0) {
    return -1;
  }

  float pctFloat = ((DIST_VACIO_CM - dist) / (DIST_VACIO_CM - DIST_LLENO_CM)) * 100.0f;
  int pct = (int)round(pctFloat);
  return constrain(pct, 0, 100);
}

void conectarWiFi() {
  if (WiFi.status() == WL_CONNECTED) return;
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
  }
}

void mandarDato(int pct) {
  if (pct < 0) {
    Serial.println("Lectura ultrasónica inválida, no se envía.");
    return;
  }

  if (WiFi.status() != WL_CONNECTED) return;

  HTTPClient http;
  http.begin(PB_URL);
  http.addHeader("Content-Type", "application/json");

  bool estaLleno = (pct >= 80);

  JsonDocument doc;
  doc["Codigo"] = "P1-01";
  doc["select"] = "Peine 1";
  doc["Llenado"] = pct;
  doc["Lleno"] = estaLleno;

  String jsonStr;
  serializeJson(doc, jsonStr);

  int codigoHttp = http.PATCH(jsonStr);
  Serial.print("HTTP: ");
  Serial.print(codigoHttp);
  Serial.print(" -> Llenado: ");
  Serial.print(pct);
  Serial.print("% | Lleno: ");
  Serial.println(estaLleno ? "true" : "false");

  http.end();
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_TRIG, OUTPUT);
  pinMode(PIN_ECHO, INPUT);
  conectarWiFi();
}

void loop() {
  conectarWiFi();
  if (millis() - ultimoEnvio >= TIEMPO_ENVIO) {
    ultimoEnvio = millis();
    int pct = leerPorcentaje();
    mandarDato(pct);
  }
}