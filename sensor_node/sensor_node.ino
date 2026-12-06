
#include "AdafruitIO_WiFi.h"
#include "DHT.h"

// ---------- USER CONFIGURATION ----------
#define WIFI_SSID       "YOUR_WIFI_NAME"
#define WIFI_PASSWORD   "YOUR_WIFI_PASSWORD"
#define IO_USERNAME     "YOUR_ADAFRUIT_IO_USERNAME"
#define IO_KEY          "YOUR_ADAFRUIT_IO_KEY"

#define DHTPIN          18
#define DHTTYPE         DHT11
#define BUTTON_PIN      34


#define BUTTON_ACTIVE_LEVEL HIGH

const unsigned long PUBLISH_INTERVAL_MS = 10000UL;


AdafruitIO_WiFi io(IO_USERNAME, IO_KEY, WIFI_SSID, WIFI_PASSWORD);
AdafruitIO_Feed *temperatureFeed = io.feed("temperature");
AdafruitIO_Feed *presenceFeed = io.feed("presence");

DHT dht(DHTPIN, DHTTYPE);

unsigned long lastPublishTime = 0;
int lastPresence = -1;

void connectToAdafruitIO() {
  Serial.print("Connecting to Adafruit IO");
  io.connect();

  while (io.status() < AIO_CONNECTED) {
    Serial.print(".");
    io.run();
    delay(500);
  }

  Serial.println();
  Serial.println("Connected to Adafruit IO");
}

void setup() {
  Serial.begin(115200);
  delay(500);

  pinMode(BUTTON_PIN, INPUT); // GPIO34 has no internal pull-up/down
  dht.begin();

  connectToAdafruitIO();
}

void loop() {
  io.run();

  const unsigned long now = millis();
  if (now - lastPublishTime < PUBLISH_INTERVAL_MS) {
    return;
  }
  lastPublishTime = now;

  float temperatureC = dht.readTemperature();
  if (isnan(temperatureC)) {
    Serial.println("DHT11 read failed; temperature not published.");
  } else {
    temperatureFeed->save(temperatureC);
    Serial.print("Temperature published: ");
    Serial.print(temperatureC);
    Serial.println(" C");
  }

  int buttonValue = digitalRead(BUTTON_PIN);
  int presence = (buttonValue == BUTTON_ACTIVE_LEVEL) ? 1 : 0;

  if (presence != lastPresence) {
    presenceFeed->save(presence);
    lastPresence = presence;
  }

  Serial.print("Presence: ");
  Serial.println(presence ? "DETECTED (1)" : "NOT DETECTED (0)");
}
