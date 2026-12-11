
#include <ESP8266WiFi.h>
#include <Wire.h>
#include <DHT.h>
#include <KiwisIoT.h>

// ------------ WIFI SETTINGS ------------
const char* ssid = "wifiname";
const char* password = "wifi password";

// ------------ KIWISIOT DASHBOARD ------------
const char* topic = "dash_ID";

KiwisIoT kiwisiot(ssid, password, topic);

// ------------ PIN CONFIGURATION ------------
#define DHTPIN D4
#define DHTTYPE DHT11

#define BUZZER_PIN D7

// MPU6050 I2C address
#define MPU6050_ADDR 0x68

DHT dht(DHTPIN, DHTTYPE);

// ------------ VARIABLES ------------
float temperature = 0;
float humidity = 0;

float accelX = 0;
float accelY = 0;
float accelZ = 0;

float movementIntensity = 0;

String activityStatus = "IDLE";

int alertStatus = 0;

unsigned long previousDHT = 0;
unsigned long previousMPU = 0;
unsigned long previousCloud = 0;
unsigned long previousPrint = 0;

const unsigned long DHT_INTERVAL = 2000;
const unsigned long MPU_INTERVAL = 100;
const unsigned long CLOUD_INTERVAL = 5000;
const unsigned long PRINT_INTERVAL = 2000;

// ------------ MPU6050 INITIALIZATION ------------
void initializeMPU6050() {
  Wire.beginTransmission(MPU6050_ADDR);
  Wire.write(0x6B);
  Wire.write(0x00); // Wake up MPU6050
  byte error = Wire.endTransmission();

  if (error == 0) {
    Serial.println("MPU6050 Connected Successfully");
  } else {
    Serial.println("MPU6050 Connection Failed!");
  }

  // Accelerometer range: +/- 2g
  Wire.beginTransmission(MPU6050_ADDR);
  Wire.write(0x1C);
  Wire.write(0x00);
  Wire.endTransmission();
}

// ------------ READ MPU6050 ------------
bool readMPU6050() {
  Wire.beginTransmission(MPU6050_ADDR);
  Wire.write(0x3B);

  if (Wire.endTransmission(false) != 0) {
    return false;
  }

  if (Wire.requestFrom(MPU6050_ADDR, 6, true) != 6) {
    return false;
  }

  int16_t rawX = (Wire.read() << 8) | Wire.read();
  int16_t rawY = (Wire.read() << 8) | Wire.read();
  int16_t rawZ = (Wire.read() << 8) | Wire.read();

  // Convert raw readings into g
  accelX = rawX / 16384.0;
  accelY = rawY / 16384.0;
  accelZ = rawZ / 16384.0;

  return true;
}

// ------------ ACTIVITY DETECTION ------------
void calculateActivity() {
  // Total acceleration magnitude
  float magnitude = sqrt(
    accelX * accelX +
    accelY * accelY +
    accelZ * accelZ
  );

  // Remove gravity baseline (approximately 1g)
  movementIntensity = abs(magnitude - 1.0) * 100.0;

  if (movementIntensity < 8) {
    activityStatus = "IDLE";
    alertStatus = 0;
  }
  else if (movementIntensity < 35) {
    activityStatus = "LIGHT";
    alertStatus = 0;
  }
  else if (movementIntensity < 80) {
    activityStatus = "MODERATE";
    alertStatus = 0;
  }
  else {
    activityStatus = "HIGH";
    alertStatus = 1;
  }

  // Buzzer alert for high movement
  digitalWrite(BUZZER_PIN, alertStatus ? HIGH : LOW);
}

// ------------ READ DHT11 ------------
void readDHT11() {
  float t = dht.readTemperature();
  float h = dht.readHumidity();

  if (!isnan(t) && !isnan(h)) {
    temperature = t;
    humidity = h;
  } else {
    Serial.println("DHT11 reading failed!");
  }
}

// ------------ SEND KIWISIOT DATA ------------
void sendKiwisIoT() {
  // Channel 0: Temperature
  // Channel 1: Humidity
  // Channel 2: Movement Intensity
  // Channel 3: Activity Status (0=IDLE, 1=LIGHT, 2=MODERATE, 3=HIGH)
  // Channel 4: Alert Status (0=Normal, 1=Alert)

  int activityValue = 0;

  if (activityStatus == "LIGHT") {
    activityValue = 1;
  }
  else if (activityStatus == "MODERATE") {
    activityValue = 2;
  }
  else if (activityStatus == "HIGH") {
    activityValue = 3;
  }

  kiwisiot.send("0", temperature);
  kiwisiot.send("1", humidity);
  kiwisiot.send("2", movementIntensity);
  kiwisiot.send("3", activityValue);
  kiwisiot.send("4", alertStatus);

  Serial.println("[TX] Data sent to KiwisIoT");
}

// ------------ SETUP ------------
void setup() {
  Serial.begin(115200);

  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);

  Wire.begin(D2, D1);

  dht.begin();

  Serial.println();
  Serial.println("SMART FITNESS ACTIVITY MONITORING");
  Serial.println("--------------------------------");

  initializeMPU6050();

  kiwisiot.begin();

  Serial.println("System Initialized");
}

// ------------ MAIN LOOP ------------
void loop() {
  // Maintain KiwisIoT connection
  kiwisiot.run();

  unsigned long currentTime = millis();

  // Read MPU6050
  if (currentTime - previousMPU >= MPU_INTERVAL) {
    previousMPU = currentTime;

    if (readMPU6050()) {
      calculateActivity();
    } else {
      Serial.println("MPU6050 read error!");
    }
  }

  // Read DHT11
  if (currentTime - previousDHT >= DHT_INTERVAL) {
    previousDHT = currentTime;
    readDHT11();
  }

  // Send data to KiwisIoT
  if (currentTime - previousCloud >= CLOUD_INTERVAL) {
    previousCloud = currentTime;
    sendKiwisIoT();
  }

  // Serial Monitor output
  if (currentTime - previousPrint >= PRINT_INTERVAL) {
    previousPrint = currentTime;

    Serial.println();
    Serial.println("===== FITNESS ACTIVITY =====");

    Serial.print("Temperature: ");
    Serial.print(temperature);
    Serial.println(" C");

    Serial.print("Humidity: ");
    Serial.print(humidity);
    Serial.println(" %");

    Serial.print("Acceleration X: ");
    Serial.println(accelX);

    Serial.print("Acceleration Y: ");
    Serial.println(accelY);

    Serial.print("Acceleration Z: ");
    Serial.println(accelZ);

    Serial.print("Movement Intensity: ");
    Serial.println(movementIntensity);

    Serial.print("Activity Status: ");
    Serial.println(activityStatus);

    Serial.print("Alert Status: ");
    Serial.println(alertStatus);

    Serial.println("============================");
  }
}
