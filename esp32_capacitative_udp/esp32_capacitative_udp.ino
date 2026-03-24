#include <WiFi.h>
#include <WiFiUDP.h>

// WiFi credentials
const char* ssid = "MANGO";
const char* password = "remotamente";

// UDP settings
WiFiUDP udp;
const char* udpAddress = "192.168.30.255";
const int udpPort = 8001;

// set pin numbers
const int touchPin = 13; 
const int ledPin = 2;

// change with your threshold value
const int threshold = 20;
// variable for storing the touch pin value 
int touchValue;

void setup(){
  Serial.begin(115200);
  delay(1000); // give me time to bring up serial monitor
  // initialize the LED pin as an output:
  pinMode (ledPin, OUTPUT);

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

void loop(){
  // read the state of the pushbutton value:
  touchValue = touchRead(touchPin);
  // Convert the value to a string
  String dataString = String(touchValue);
  udp.beginPacket(udpAddress, udpPort);
  udp.println("touch/, "+dataString+".0");
  udp.endPacket();

  Serial.println(touchValue);
  // check if the touchValue is below the threshold
  // if it is, set ledPin to HIGH
  if(touchValue < threshold){
    // turn LED on
    digitalWrite(ledPin, HIGH);
   // Serial.println(" - LED on");
  }
  else{
    // turn LED off
    digitalWrite(ledPin, LOW);
    //Serial.println(" - LED off");
  }
  delay(100);
}