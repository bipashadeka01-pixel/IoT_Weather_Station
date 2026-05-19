#include <DHT.h>
#include <WiFi.h>
#include <HTTPClient.h>

#define DHTPIN 4
#define DHTTYPE DHT22

DHT dht(DHTPIN, DHTTYPE);

const char* ssid = "YourSSID";
const char* password = "YourPassword";

String apiKey = "YOUR_THINGSPEAK_API_KEY";
String server = "http://api.thingspeak.com/update";

void setup() {
  Serial.begin(115200);
  dht.begin();

  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("WiFi connected");
}

void loop() {
  float humidity = dht.readHumidity();
  float temperature = dht.readTemperature();

  if (isnan(humidity) || isnan(temperature)) {
    Serial.println("Sensor read error!");
    delay(2000);
    return;
  }

  Serial.print("Temperature: ");
  Serial.print(temperature);
  Serial.print(" C | Humidity: ");
  Serial.print(humidity);
  Serial.println(" %");

  checkAlerts(temperature, humidity);
  sendToThingSpeak(temperature, humidity);

  delay(2000);
}

void sendToThingSpeak(float temp, float hum) {
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;

    String url = server + "?api_key=" + apiKey
               + "&field1=" + String(temp)
               + "&field2=" + String(hum);

    http.begin(url);
    int httpCode = http.GET();

    Serial.println(httpCode == 200 ? "Upload OK" : "Upload Failed");

    http.end();
  }

  delay(15000);
}

void checkAlerts(float temp, float hum) {
  if (temp > 35.0) {
    Serial.println("ALERT: High temperature!");
  }

  if (hum > 90.0) {
    Serial.println("ALERT: High humidity!");
  }
}
