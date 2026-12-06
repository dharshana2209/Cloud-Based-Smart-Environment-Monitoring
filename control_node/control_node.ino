

#include "AdafruitIO_WiFi.h"

// ---------- USER CONFIGURATION ----------
#define WIFI_SSID       "YOUR_WIFI_NAME"
#define WIFI_PASSWORD   "YOUR_WIFI_PASSWORD"
#define IO_USERNAME     "YOUR_ADAFRUIT_IO_USERNAME"
#define IO_KEY          "YOUR_ADAFRUIT_IO_KEY"


#define CONTROL_LED_PIN 2
#define LED_ACTIVE_LEVEL HIGH

AdafruitIO_WiFi io(IO_USERNAME, IO_KEY, WIFI_SSID, WIFI_PASSWORD);
AdafruitIO_Feed *masterSwitchFeed = io.feed("master-switch");
AdafruitIO_Feed *masterStatusFeed = io.feed("master-status");

bool masterEnabled = false;

void handleMasterSwitch(AdafruitIO_Data *data) {
  // Supports dashboard values such as 1/0 or ON/OFF.
  String value = data->toString();
  value.trim();
  value.toUpperCase();

  masterEnabled = (value == "1" || value == "ON" ||
                   value == "TRUE" || value == "YES");

  digitalWrite(CONTROL_LED_PIN,
               masterEnabled ? LED_ACTIVE_LEVEL : !LED_ACTIVE_LEVEL);

  masterStatusFeed->save(masterEnabled ? 1 : 0);

  Serial.print("Master switch: ");
  Serial.println(masterEnabled ? "ON" : "OFF");
}

void setup() {
  Serial.begin(115200);
  delay(500);

  pinMode(CONTROL_LED_PIN, OUTPUT);
  digitalWrite(CONTROL_LED_PIN, !LED_ACTIVE_LEVEL);

  masterSwitchFeed->onMessage(handleMasterSwitch);

  Serial.print("Connecting to Adafruit IO");
  io.connect();

  while (io.status() < AIO_CONNECTED) {
    Serial.print(".");
    io.run();
    delay(500);
  }

  Serial.println();
  Serial.println("Connected to Adafruit IO");
  masterSwitchFeed->get();
}

void loop() {
  io.run();
}
