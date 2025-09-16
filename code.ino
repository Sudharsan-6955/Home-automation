#include <ESP8266WiFi.h>
#include <WiFiUdp.h>

WiFiUDP udp;
const int port = 12345;

const int micPin = A0;       // Mic input
const int buttonPin = 12;    // Push-to-talk button

const char* ssid = "WalkieTalkieAP";
const char* password = "password123";

IPAddress rxIP;

void setup() {
  Serial.begin(115200);

  // Start AP
  WiFi.softAP(ssid, password);
  udp.begin(port);

  pinMode(buttonPin, INPUT_PULLUP); // Button pressed = LOW

  Serial.println("TX Device Ready (Press button to talk)...");
}

void loop() {
  // Check button state
  if (digitalRead(buttonPin) == LOW) {
    // Button pressed → Transmit audio
    int micValue = analogRead(micPin);

    if (rxIP) {
      char buffer[10];
      sprintf(buffer, "%d", micValue);
      udp.beginPacket(rxIP, port);
      udp.write(buffer);
      udp.endPacket();
    }
  }

  // Always check for RX hello packet
  int packetSize = udp.parsePacket();
  if (packetSize) {
    rxIP = udp.remoteIP();
    Serial.printf("RX Connected: %s\n", rxIP.toString().c_str());
  }

  delay(1); // reduce lag
}
