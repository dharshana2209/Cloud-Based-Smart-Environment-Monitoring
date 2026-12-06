
#include "AdafruitIO_WiFi.h"

// ---------- USER CONFIGURATION ----------
#define WIFI_SSID       "YOUR_WIFI_NAME"
#define WIFI_PASSWORD   "YOUR_WIFI_PASSWORD"
#define IO_USERNAME     "YOUR_ADAFRUIT_IO_USERNAME"
#define IO_KEY          "YOUR_ADAFRUIT_IO_KEY"


#define BUZZER_PIN      25
#define ALERT_LED_PIN   26
#define OUTPUT_ACTIVE_LEVEL HIGH


const float TEMPERATURE_THRESHOLD_C = 30.0;

AdafruitIO_WiFi io(IO_USERNAME, IO_KEY, WIFI_SSID, WIFI_PASSWORD);

AdafruitIO_Feed *temperatureFeed = io.feed("temperature");
AdafruitIO_Feed *presenceFeed = io.feed("presence");
AdafruitIO_Feed *masterSwitchFeed = io.feed("master-switch");
AdafruitIO_Feed *alertStatusFeed = io.feed("alert-status");

float latestTemperatureC = NAN;
int latestPresence = 0;
bool masterEnabled = false;
bool alertActive = false;

void applyAlertOutput() {
  bool shouldAlert = masterEnabled &&
                     !isnan(latestTemperatureC) &&
                     latestTemperatureC >= TEMPERATURE_THRESHOLD_C;

  if (shouldAlert == alertActive) {
    return;
  }

  alertActive = shouldAlert;

  digitalWrite(ALERT_LED_PIN,
               alertActive ? OUTPUT_ACTIVE_LEVEL : !OUTPUT_ACTIVE_LEVEL);
  digitalWrite(BUZZER_PIN,
               alertActive ? OUTPUT_ACTIVE_LEVEL : !OUTPUT_ACTIVE_LEVEL);

  alertStatusFeed->save(alertActive ? 1 : 0);

  Serial.print("Alert status: ");
  Serial.println(alertActive ? "ACTIVE" : "NORMAL");
}

void handleTemperature(AdafruitIO_Data *data) {
  latestTemperatureC = data->toFloat();

  Serial.print("Received temperature: ");
  Serial.print(latestTemperatureC);
  Serial.println(" C");

  applyAlertOutput();
}

void handlePresence(AdafruitIO_Data *data) {
  latestPresence = data->toInt();

  Serial.print("Received presence: ");
  Serial.println(latestPresence ? "DETECTED" : "NOT DETECTED");

  // Presence is monitored; it does not independently trigger the alarm
  // because that behaviour is not specified in the report.
}

void handleMasterSwitch(AdafruitIO_Data *data) {
  String value = data->toString();
  value.trim();
  value.toUpperCase();

  masterEnabled = (value == "1" || value == "ON" ||
                   value == "TRUE" || value == "YES");

  Serial.print("Master switch: ");
  Serial.println(masterEnabled ? "ON" : "OFF");

  applyAlertOutput();
}

void setup() {
  Serial.begin(115200);
  delay(500);

  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(ALERT_LED_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, !OUTPUT_ACTIVE_LEVEL);
  digitalWrite(ALERT_LED_PIN, !OUTPUT_ACTIVE_LEVEL);

  temperatureFeed->onMessage(handleTemperature);
  presenceFeed->onMessage(handlePresence);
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

  temperatureFeed->get();
  presenceFeed->get();
  masterSwitchFeed->get();
}

void loop() {
  io.run();
  applyAlertOutput();
}
