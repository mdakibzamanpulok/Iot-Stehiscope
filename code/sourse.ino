#include <WiFi.h>
#include <HTTPClient.h>
 
const char* ssid = "";
const char* password = "";
 
String apiKey = "QPBUMT6Y379FNSTK";
const char* server = "http://api.thingspeak.com/update?api_key=QPBUMT6Y379FNSTK";
 
// ADC pin
int micPin = 34;  
 
void setup() {
  Serial.begin(115200);
 
  // Connect WiFi
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi...");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nConnected!");
}
 
void loop() {
  // Read microphone value
  int soundValue = analogRead(micPin);
  Serial.print("Sound: ");
  Serial.println(soundValue);
 
  // Send data to ThingSpeak
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
 
    String url = String(server) + "?api_key=" + apiKey + "&field1=" + String(soundValue);
 
    http.begin(url);
    int httpCode = http.GET();
 
    if (httpCode > 0) {
      Serial.println("Posted to ThingSpeak!");
    } else {
      Serial.println("Error posting");
    }
 
    http.end();
  }
 
  delay(1000); // 1 second
}