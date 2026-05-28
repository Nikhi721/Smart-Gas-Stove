#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// Temperature sensor pins
#define TEMP1_PIN 4
#define TEMP2_PIN 5

// Heater LEDs
#define HEATER1_LED 19
#define HEATER2_LED 20

// Device States
enum DeviceState {
  IDLE,
  HEATING,
  OTA_UPDATE,
  ERROR_STATE
};

DeviceState currentState = IDLE;

// Variables
float temp1 = 0;
float temp2 = 0;

bool wifiConnected = true;
bool bleConnected = false;
bool otaRunning = false;

void setup() {

  Serial.begin(115200);

  // OLED I2C Pins
  Wire.begin(21, 18);

  // OLED Setup
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED Failed");
    while(true);
  }

  // LED Output
  pinMode(HEATER1_LED, OUTPUT);
  pinMode(HEATER2_LED, OUTPUT);

  // Welcome Screen
  display.clearDisplay();

  display.setTextSize(1);
  display.setTextColor(WHITE);

  display.setCursor(10, 10);
  display.println("SMART GAS STOVE");

  display.setCursor(10, 30);
  display.println("System Starting...");

  display.display();

  delay(2000);
}

void loop() {

  // Read Potentiometers
  int sensor1 = analogRead(TEMP1_PIN);
  int sensor2 = analogRead(TEMP2_PIN);

  // Convert to Temperature
  temp1 = map(sensor1, 0, 4095, 20, 300);
  temp2 = map(sensor2, 0, 4095, 20, 300);

  // Heater Logic
  if(temp1 > 150) {
    digitalWrite(HEATER1_LED, HIGH);
  } else {
    digitalWrite(HEATER1_LED, LOW);
  }

  if(temp2 > 150) {
    digitalWrite(HEATER2_LED, HIGH);
  } else {
    digitalWrite(HEATER2_LED, LOW);
  }

  // Device State Logic
  if(otaRunning) {
    currentState = OTA_UPDATE;
  }
  else if(temp1 > 150 || temp2 > 150) {
    currentState = HEATING;
  }
  else {
    currentState = IDLE;
  }

  // Simulate BLE Connection
  if(temp1 > 250) {
    bleConnected = true;
  } else {
    bleConnected = false;
  }

  // Simulate OTA Trigger
  if(temp2 > 250) {
    otaRunning = true;
  } else {
    otaRunning = false;
  }

  // OLED Display
  display.clearDisplay();

  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println("SMART GAS STOVE");

  display.setCursor(0, 15);
  display.print("Zone1: ");
  display.print(temp1);
  display.println(" C");

  display.setCursor(0, 28);
  display.print("Zone2: ");
  display.print(temp2);
  display.println(" C");

  display.setCursor(0, 41);

  if(wifiConnected) {
    display.println("WiFi: Connected");
  } else {
    display.println("WiFi: Offline");
  }

  display.setCursor(0, 52);

  if(currentState == IDLE) {
    display.println("State: IDLE");
  }

  if(currentState == HEATING) {
    display.println("State: HEATING");
  }

  if(currentState == OTA_UPDATE) {
    display.println("State: OTA");
  }

  if(currentState == ERROR_STATE) {
    display.println("State: ERROR");
  }

  display.display();

  // Serial Monitor Logs
  Serial.println("===========");
  Serial.print("Zone1 Temp: ");
  Serial.println(temp1);

  Serial.print("Zone2 Temp: ");
  Serial.println(temp2);

  Serial.print("BLE: ");
  Serial.println(bleConnected);ō

  Serial.print("OTA: ");
  Serial.println(otaRunning);

  delay(1000);
}