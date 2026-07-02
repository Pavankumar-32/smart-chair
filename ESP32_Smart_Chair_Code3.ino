#include <Adafruit_NeoPixel.h>
#include <WiFi.h>
#include <SinricPro.h>
#include <SinricProSwitch.h>

//  CONFIG 
#define WIFI_SSID     "WIFI_SSID"
#define WIFI_PASS     "WIFI_PASSWORD"
#define APP_KEY       "SINRICPRO_APP_KEY"
#define APP_SECRET    "SINRICPRO_APP_SECRET"
#define DEVICE_ID     "SINRICPRO_DEVICE_ID"

//  PINS 
#define TRIG_PIN   19
#define ECHO_PIN   18
#define BUZZ_PIN   14
#define RGB_PIN    4
#define NUMPIXELS  1

// Accelerometer analog pins
#define xPin 34
#define yPin 36
#define zPin 39

//  THRESHOLDS 
const int Z_GOOD_MIN = 1300;
const int Z_GOOD_MAX = 2800;
const int DISTANCE_THRESHOLD = 30; // cm

//  OBJECTS 
Adafruit_NeoPixel rgbLed(NUMPIXELS, RGB_PIN, NEO_GRB + NEO_KHZ800);
SinricProSwitch& mySwitch = SinricPro[DEVICE_ID];

//  VARIABLES 
long duration;
int distance;
unsigned long sitStartTime = 0;
bool isSitting = false;
bool triggeredAlexa = false;

//  CALLBACKS 
bool onPowerState(const String &deviceId, bool &state) {
  // Required callback for SinricPro, not used here
  return true;
}

//  FUNCTIONS 
void setWhite(bool on) {
  if (on) {
    rgbLed.setPixelColor(0, rgbLed.Color(255, 255, 255)); // White
  } else {
    rgbLed.setPixelColor(0, rgbLed.Color(0, 0, 0));        // Off
  }
  rgbLed.show();
}

void setupWiFi() {
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  Serial.print("Connecting to Wi-Fi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi connected!");
}

void setup() {
  Serial.begin(115200);

  setupWiFi();

  mySwitch.onPowerState(onPowerState);
  SinricPro.begin(APP_KEY, APP_SECRET);
  Serial.println("[INFO] SinricPro.begin() called!");
  SinricPro.restoreDeviceStates(true);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(BUZZ_PIN, OUTPUT);
  digitalWrite(BUZZ_PIN, LOW);

  pinMode(xPin, INPUT);
  pinMode(yPin, INPUT);
  pinMode(zPin, INPUT);

  rgbLed.begin();
  rgbLed.setBrightness(100);
  rgbLed.show();

  Serial.println("System ready: Ultrasonic + Posture + Alexa.");
}

long getDistanceCM() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 25000);
  return duration / 58.2; // Convert to cm
}

void loop() {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("⚠️ ESP32 not connected to Wi-Fi");
  } else {
    Serial.println("✅ ESP32 is connected to Wi-Fi");
  }

  SinricPro.handle();

  //  Ultrasonic Sensor 
  distance = getDistanceCM();
  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  if (distance > 0 && distance <= DISTANCE_THRESHOLD) {
    if (!isSitting) {
      sitStartTime = millis();
      isSitting = true;
      setWhite(true);
      Serial.println("Person detected. RGB = White");

      if (!triggeredAlexa) {
        Serial.println("Triggering Alexa routine...");
        mySwitch.sendPowerStateEvent(false); // Force OFF
        delay(500);                          // Give Alexa time
        mySwitch.sendPowerStateEvent(true);  // Then ON to trigger
        triggeredAlexa = true;
      }
    } else {
      if (millis() - sitStartTime >= 10000) {
        if ((millis() / 500) % 2 == 0) {
          digitalWrite(BUZZ_PIN, HIGH);
        } else {
          digitalWrite(BUZZ_PIN, LOW);
        }
      }
    }
  } else {
    if (isSitting) {
      Serial.println("Person left. RGB OFF.");
    }
    isSitting = false;
    triggeredAlexa = false; // Reset Alexa trigger state
    digitalWrite(BUZZ_PIN, LOW);
    setWhite(false);
  }

  // ------------ Accelerometer Posture Check ------------
  int xValue = analogRead(xPin);
  int yValue = analogRead(yPin);
  int zValue = analogRead(zPin);

  String postureStatus;
  if (zValue >= Z_GOOD_MIN && zValue <= Z_GOOD_MAX) {
    postureStatus = "Posture: GOOD";
    // Buzzer stays off
  } else {
    postureStatus = "Posture: BAD";
    digitalWrite(BUZZ_PIN, HIGH); // Extra buzz for bad posture
  }

  Serial.print("Posture → X: ");
  Serial.print(xValue);
  Serial.print(" Y: ");
  Serial.print(yValue);
  Serial.print(" Z: ");
  Serial.print(zValue);
  Serial.print(" → ");
  Serial.println(postureStatus);

  delay(500);
}
