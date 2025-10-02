#include <DecentIoT.h>
#include <WiFi.h>
#include <DHT.h>

// Firmware configuration: you will get this from the Overview tab in the DecentIoT WebApp after configure the decent project.
//Follow the setup process in https://docs.decentiot.cloud
#define MQTT_BROKER "9f5be305ec5d42c3b3e6801185bb173f.s1.eu.hivemq.cloud" 
#define MQTT_PORT 8883
#define MQTT_USERNAME "Testuser123"
#define MQTT_PASSWORD "Testuser123"
#define PROJECT_ID "68dec9f5b41134001a6caaa0"
#define USER_ID "68c3b91037e678f91fbb6d2b"
#define DEVICE_ID "68deca4eb41134001a6caab3"

// WiFi credentials it's for simulation
#define WIFI_SSID "Wokwi-GUEST"
#define WIFI_PASS ""

// ESP pin definitions from diagram.json
#define LED1_PIN 13    // Green LED
#define LED2_PIN 12    // Yellow LED
#define DHT_PIN 4       // DHT22 sensor pin (ESP32 GPIO 4)
#define DHT_TYPE DHT22  //

// DHT sensor instance
DHT dht(DHT_PIN, DHT_TYPE);

// Green LED state handler
DECENTIOT_RECEIVE(P0)
{
  digitalWrite(LED1_PIN, value);
  Serial.printf("[P0] LED state = %s\n", value ? "ON" : "OFF");
}
// Yellow LED state handler
DECENTIOT_RECEIVE(P1)
{
  digitalWrite(LED2_PIN, value);
  Serial.printf("[P1] LED state = %s\n", value ? "ON" : "OFF");
}

DECENTIOT_SEND(P2, 5*1000)
{
  float temperature = dht.readTemperature();
  if (!isnan(temperature))
  {
    DecentIoT.write(P2, temperature);
    Serial.printf("[P2] Temperature = %.2f\n", temperature);
  }
}

DECENTIOT_SEND(P3, 5*1000)
{
  float humidity = dht.readHumidity();
  if (!isnan(humidity))
  {
    DecentIoT.write(P3, humidity);
    Serial.printf("[P3] Humidity = %.2f\n", humidity);
  }
}

// Sending a message from device to cloud
DECENTIOT_SEND(P4, 30*1000)
{
  static int count = 0;
  String message = "ESP32 Connected! Count: " + String(count++);
  DecentIoT.write(P4, message.c_str());
  Serial.println("[P4] Sent: " + message);
}

void setup()
{
  Serial.begin(115200);
  Serial.println("\n--- Initializing DecentIoT Device ---");

  // Initialize LED pin
  pinMode(LED1_PIN, OUTPUT);
  pinMode(LED2_PIN, OUTPUT);

  digitalWrite(LED1_PIN, LOW); // Ensure LED is off initially
  digitalWrite(LED2_PIN, LOW); // Ensure LED is off initially

  // User handles WiFi connection
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  while (WiFi.status() != WL_CONNECTED)
  {
    delay(500);
    Serial.print(".");
  }
  Serial.println("WiFi connected!");

  // Now start DecentIoT (cloud connection)
  DecentIoT.begin(MQTT_BROKER, MQTT_PORT, MQTT_USERNAME, MQTT_PASSWORD, PROJECT_ID, USER_ID, DEVICE_ID);
  
  // Initialize DHT sensor
  dht.begin();
  
}

void loop()
{
  // User checks WiFi and reconnects if needed
  if (WiFi.status() != WL_CONNECTED)
  {
    Serial.println("[WiFi] Disconnected! Reconnecting...");
    WiFi.disconnect();
    WiFi.begin(WIFI_SSID, WIFI_PASS);
    // Optionally: wait for connection, show status, etc.
    int attempts = 0;
    while (WiFi.status() != WL_CONNECTED && attempts < 20)
    {
      delay(500);
      Serial.print(".");
      attempts++;
    }
    if (WiFi.status() == WL_CONNECTED)
    {
      Serial.println("WiFi reconnected! Restarting device...");
      delay(1000);
      //ESP.restart();
    }
  }

  DecentIoT.run();
  delay(10);
}