#include <DHT.h>
#include <ESP8266WiFi.h>
#include "ThingSpeak.h"

// DHT22 settings
#define DHTPIN 4          // DHT22 data pin (D2 corresponds to GPIO 4)
#define DHTTYPE DHT22     // DHT 22 (AM2302)

// EC sensor settings
#define EC_PIN A0         // EC sensor output pin

DHT dht(DHTPIN, DHTTYPE);

// WiFi settings
const char* ssid = "Big_boss";          // Replace with your network SSID
const char* password = "mumbai@24";   // Replace with your network password

// ThingSpeak settings
unsigned long myChannelNumber = 2889696; // Replace with your ThingSpeak channel number
const char* myWriteAPIKey = "K4794V5532SFZJ6M"; // Replace with your ThingSpeak Write API Key

WiFiClient client; // Create a WiFiClient object

void setup() {
  Serial.begin(115200);
  dht.begin();

  // Connect to Wi-Fi
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.println("Connecting to WiFi...");
  }
  Serial.println("Connected to WiFi");

  ThingSpeak.begin(client); // Initialize ThingSpeak with the WiFiClient
}

void loop() {
  // Read DHT22 data
  float humidity = dht.readHumidity();
  float temperature = dht.readTemperature(); // Celsius
  float temperatureF = dht.readTemperature(true); // Fahrenheit

  // Read EC sensor data
  int ecValue = analogRead(EC_PIN); // Read the analog value from EC sensor

  // Print the values to Serial Monitor
  Serial.print("Humidity: ");
  Serial.print(humidity);
  Serial.print(" %\t");
  Serial.print("Temperature: ");
  Serial.print(temperature);
  Serial.print(" °C\t");
  Serial.print("Temperature: ");
  Serial.print(temperatureF);
  Serial.print(" °F\t");
  Serial.print("EC Value: ");
  Serial.println(ecValue);

  // Write to ThingSpeak
  ThingSpeak.setField(1, temperature); // Field 1 for temperature
  ThingSpeak.setField(2, humidity);    // Field 2 for humidity
  ThingSpeak.setField(3, ecValue);     // Field 3 for EC value

  // Update ThingSpeak
  int x = ThingSpeak.writeFields(myChannelNumber, myWriteAPIKey);
  if (x == 200) {
    Serial.println("Channel update successful.");
  } else {
    Serial.println("Problem updating channel. HTTP error code " + String(x));
  }

  // Wait a bit before the next loop
  delay(20000); // Wait 20 seconds before the next update}
