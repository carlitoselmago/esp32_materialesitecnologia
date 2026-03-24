#include <WiFi.h>
#include <WiFiUdp.h>
#include <TFT_eSPI.h>

TFT_eSPI tft = TFT_eSPI();
WiFiUDP udp;

const char* ssid = "MANGO";
const char* password = "remotamente";

const int udpPort = 1234;
char incomingPacket[255];

void setup() {
  Serial.begin(115200);

  tft.init();
tft.setRotation(1);

// manual offset correction
  //tft.setViewport(52, 40, 135, 240);
  tft.setViewport(0, 0, 135, 240);
  tft.fillScreen(TFT_WHITE);
  tft.setTextColor(TFT_BLACK);
  tft.setTextSize(2);

  // Connect WiFi
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
  }

  // Show IP (important!)
  tft.drawString(WiFi.localIP().toString(), 10, 10);

  // Start UDP
  udp.begin(udpPort);
}

void loop() {
  int packetSize = udp.parsePacket();
  if (packetSize) {
    int len = udp.read(incomingPacket, 255);
    if (len > 0) {
      incomingPacket[len] = 0;
    }

    // Clear screen and display message
    tft.fillScreen(TFT_WHITE);
    tft.drawString(incomingPacket, 10, 10);

    Serial.println(incomingPacket);
  }
}