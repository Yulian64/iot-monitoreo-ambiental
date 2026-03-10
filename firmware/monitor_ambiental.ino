#include <DHT22.h>
#include <Wire.h>
#include <RTClib.h>
#include <SPI.h>
#include <SD.h>
#include <LiquidCrystal_I2C.h>

// === Pines sensores===
#define DHT1_PIN 5
#define DHT2_PIN 32

// === Pin SD===
#define SD_CS 15

// === Pines ventilador (L298N) ===
#define FAN_IN1 26
#define FAN_IN2 27

const float TEMP_ON = 26.0;
const float TEMP_OFF = 23.0;
bool fanState = false;

// === Objetos ===
DHT22 dht1(DHT1_PIN);
DHT22 dht2(DHT2_PIN);
RTC_DS3231 rtc;
LiquidCrystal_I2C lcd(0x27, 16, 2);  // Cambia a 0x3F si no funciona
File file;

// === Variables ===
unsigned long lastLog = 0;
const unsigned long logInterval = 600000; // 10 minutos

void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println("Iniciando sistema...");

  // --- LCD ---
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Inicializando...");
  delay(2000);
  lcd.clear();

  // --- Pines del ventilador ---
  pinMode(FAN_IN1, OUTPUT);
  pinMode(FAN_IN2, OUTPUT);
  fanOff(); // aseguramos que inicia apagado

  // --- RTC ---
  Wire.begin();
  if (!rtc.begin()) {
    Serial.println("Error: No se detecta el RTC DS3231");
    lcd.print("RTC no detectado");
    while (1);
  }

  // --- SD ---
  if (!SD.begin(SD_CS)) {
    Serial.println("Error al iniciar la SD");
    lcd.print("Error SD");
    while (1);
  }
  Serial.println("SD iniciada correctamente");

  // Crear archivo si no existe
  file = SD.open("/datalog.csv", FILE_WRITE);
  if (file) {
    if (file.size() == 0) {
      file.println("Fecha,Hora,Temp1 (°C),Hum1 (%),Temp2 (°C),Hum2 (%)");
    }
    file.close();
  }

  lcd.clear();
  lcd.print("Sistema listo!");
  delay(1500);
  lcd.clear();
}

// ----------------- CONTROL VENTILADOR -----------------
void fanOn() {
  digitalWrite(FAN_IN1, HIGH);
  digitalWrite(FAN_IN2, LOW);
}

void fanOff() {
  digitalWrite(FAN_IN1, LOW);
  digitalWrite(FAN_IN2, LOW);
}
// -------------------------------------------------------

void loop() {
  unsigned long currentMillis = millis();

  if (currentMillis - lastLog >= logInterval) {
    lastLog = currentMillis;
    logData();
  }

  // Mostrar datos actuales en pantalla
  showOnLCD();
  delay(2000); // Actualización rápida en LCD
}

// ================================================
// === REGISTRO DE DATOS EN SD =====================
// ================================================
void logData() {
  DateTime now = rtc.now();

  // Lecturas de sensores
  float t1 = dht1.getTemperature();
  float h1 = dht1.getHumidity();
  float t2 = dht2.getTemperature();
  float h2 = dht2.getHumidity();

  if (isnan(t1) || isnan(h1) || isnan(t2) || isnan(h2)) {
    Serial.println("Error en lectura de sensores");
    lcd.clear();
    lcd.print("Error sensores");
    delay(2000);
    return;
  }

  // Fecha y hora
  char fecha[20], hora[10];
  sprintf(fecha, "%02d/%02d/%04d", now.day(), now.month(), now.year());
  sprintf(hora, "%02d:%02d:%02d", now.hour(), now.minute(), now.second());

  // Mostrar en Serial
  Serial.print("[" + String(fecha) + " " + String(hora) + "] ");
  Serial.print("S1: "); Serial.print(t1); Serial.print("°C ");
  Serial.print(h1); Serial.print("% | S2: ");
  Serial.print(t2); Serial.print("°C ");
  Serial.print(h2); Serial.println("%");

  // Guardar en SD
  file = SD.open("/datalog.csv", FILE_APPEND);
  if (file) {
    file.print(fecha); file.print(",");
    file.print(hora); file.print(",");
    file.print(t1, 1); file.print(",");
    file.print(h1, 1); file.print(",");
    file.print(t2, 1); file.print(",");
    file.println(h2, 1);
    file.close();
    Serial.println("Datos guardados en SD");
  } else {
    Serial.println("Error al abrir datalog.csv");
  }
}

void showOnLCD() {
  float t1 = dht1.getTemperature();
  float h1 = dht1.getHumidity();
  float t2 = dht2.getTemperature();
  float h2 = dht2.getHumidity();

  lcd.clear();

  lcd.setCursor(0, 0);
  if (isnan(t1) || isnan(h1)) {
    lcd.print("S1: Err");
  } else {
    lcd.print("S1:");
    lcd.print(t1, 1);
    lcd.print((char)223);
    lcd.print("C ");
    lcd.print(h1, 0);
    lcd.print("%");
  }

  lcd.setCursor(0, 1);
  if (isnan(t2) || isnan(h2)) {
    lcd.print("S2: Err");
  } else {
    lcd.print("S2:");
    lcd.print(t2, 1);
    lcd.print((char)223);
    lcd.print("C ");
    lcd.print(h2, 0);
    lcd.print("%");
  }


  float maxTemp = max(t1, t2);

// Control con histéresis
if (!fanState && maxTemp >= TEMP_ON) {
    fanOn();
    fanState = true;
    Serial.println("Ventilador: ON");
}

else if (fanState && maxTemp <= TEMP_OFF) {
    fanOff();
    fanState = false;
    Serial.println("Ventilador: OFF");
  }
}


