
#include <WiFi.h>
#include <WebServer.h>
#include <DHT.h>

// WiFi information
const char* ssid = "WIFI_NETWORK";
const char* password = "WIFI_PASSWORD";

// Hardware pins
#define DHTPIN 18
#define DHTTYPE DHT22
#define LEDPIN 23

DHT dht(DHTPIN, DHTTYPE);
WebServer server(80);

// Sensor readings
float temperature = 0;
float humidity = 0;
bool sensorValid = false;
bool ledStatus = false;

// Temperature alert threshold
const float tempThreshold = 80.0;

unsigned long lastReading = 0;

// Read temperature and humidity
void readSensor() {
  float t = dht.readTemperature(true);
  float h = dht.readHumidity();

  if (isnan(t) || isnan(h)) {
    sensorValid = false;
    ledStatus = false;
    digitalWrite(LEDPIN, LOW);
    Serial.println("Sensor reading failed.");
    return;
  }

  temperature = t;
  humidity = h;
  sensorValid = true;

  // Turn LED on when temperature is too high
  ledStatus = temperature >= tempThreshold;
  digitalWrite(LEDPIN, ledStatus ? HIGH : LOW);

  Serial.print("Temperature: ");
  Serial.print(temperature);
  Serial.println(" F");

  Serial.print("Humidity: ");
  Serial.print(humidity);
  Serial.println(" %");

  Serial.print("LED: ");
  Serial.println(ledStatus ? "ON" : "OFF");
  Serial.println("--------------------");
}

// Create the local webpage
void handleRoot() {
  String html = "<!DOCTYPE html><html><head>";

  html += "<meta name='viewport' content='width=device-width, initial-scale=1'>";
  html += "<meta http-equiv='refresh' content='3'>";
  html += "<title>IoT Home Monitoring System</title>";

  html += "<style>";
  html += "body{font-family:Arial;background:#f0f2f5;text-align:center;padding:20px;}";
  html += ".card{background:white;padding:20px;margin:15px auto;max-width:400px;border-radius:10px;box-shadow:0 2px 8px #ccc;}";
  html += "h1{color:#263238;}";
  html += ".value{font-size:32px;font-weight:bold;}";
  html += ".normal{color:green;}";
  html += ".alert{color:red;}";
  html += "</style></head><body>";

  html += "<h1>IoT Home Monitoring System</h1>";
  html += "<p>ESP32 Local Monitoring Dashboard</p>";

  if (sensorValid) {
    html += "<div class='card'><h2>Temperature</h2>";
    html += "<p class='value'>" + String(temperature, 2);
    html += " &deg;F</p></div>";

    html += "<div class='card'><h2>Humidity</h2>";
    html += "<p class='value'>" + String(humidity, 2);
    html += "%</p></div>";

    html += "<div class='card'><h2>Temperature Status</h2>";

    if (ledStatus) {
      html += "<p class='alert'>High Temperature</p>";
      html += "<p>LED Alert: ON</p>";
    } else {
      html += "<p class='normal'>Normal Temperature</p>";
      html += "<p>LED Alert: OFF</p>";
    }

    html += "</div>";
  } else {
    html += "<div class='card'>";
    html += "<p class='alert'>Sensor reading unavailable</p>";
    html += "</div>";
  }

  html += "<p>Updates automatically every 3 seconds.</p>";
  html += "</body></html>";

  server.send(200, "text/html", html);
}

void setup() {
  Serial.begin(115200);
  dht.begin();

  pinMode(LEDPIN, OUTPUT);
  digitalWrite(LEDPIN, LOW);

  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);

  Serial.println("Connecting to WiFi...");

  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("WiFi connected successfully!");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());

  server.on("/", handleRoot);
  server.begin();

  Serial.println("Web server started.");

  delay(2000);
  readSensor();
  lastReading = millis();
}

void loop() {
  server.handleClient();

  if (millis() - lastReading >= 3000) {
    lastReading = millis();
    readSensor();
  }
}
