#include <WiFi.h>
#include <WiFiUDP.h>

// WiFi credentials
const char* ssid = "MANGO";
const char* password = "remotamente";

// UDP settings
WiFiUDP udp;
const char* udpAddress = "192.168.30.255";
const int udpPort = 8000;

// Photoresistor pin
const int photoresistorPin = 33;   //15; // GPIO15/D15

void setup() {
  // Initialize Serial Monitor
  Serial.begin(115200);
  
  // Initialize the photoresistor pin as an input
  pinMode(photoresistorPin, INPUT);

  
  // Connect to WiFi
  Serial.println("Connecting to WiFi...");
  
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("WiFi connected.");
  
  // Initialize UDP
  udp.begin(udpPort);
  
}

void loop() {
  // Read the analog value from the photoresistor
  int sensorValue = analogRead(photoresistorPin);
  // Convert the value to a string
  String dataString = String(sensorValue);

  // Print the value to the Serial Monitor
  if (sensorValue>0){
    Serial.println(dataString);
    
    // Send the data over UDP
    udp.beginPacket(udpAddress, udpPort);
    //udp.println(dataString);
    udp.println("light/, "+dataString+".0");
    udp.endPacket();
  }

  // Wait a bit between readings
  delay(100);
}
