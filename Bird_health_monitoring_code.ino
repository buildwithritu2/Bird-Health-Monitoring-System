#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <UniversalTelegramBot.h>
#include <OneWire.h>
#include <DallasTemperature.h>

const char* ssid = "Galaxy S23";
const char* password = "enter your password";

#define BOTtoken "Please enter your bot token id"
#define CHAT_ID "enter your chat id"

WiFiClientSecure client;
UniversalTelegramBot bot(BOTtoken, client);

// DS18B20 Temperature Sensor
#define ONE_WIRE_BUS 14
OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature sensors(&oneWire);

// Pulse Sensor
int pulsePin = 34;

void setup() {
  Serial.begin(115200);

  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("WiFi Connected!");

  client.setInsecure();

  sensors.begin();

  bot.sendMessage(CHAT_ID, "🐔 Bird Health Monitoring Started", "");
}

void loop() {

  // Read temperature
  sensors.requestTemperatures();
  float temp = sensors.getTempCByIndex(0);

  // Read pulse sensor
  int pulseValue = analogRead(pulsePin);

  // Create message
  String message = "🐔 Bird Health Monitor\n";
  message += "Temperature: ";
  message += String(temp);
  message += " °C\n";

  message += "Pulse Value: ";
  message += String(pulseValue);

  // Send Telegram message
  bot.sendMessage(CHAT_ID, message, "");

  delay(10000);
}
