#include <WiFi.h>
#include <ESPmDNS.h>
#include <ESP32Servo.h>

const char* apSSID     = "Silverhand-AP";
const char* apPassword = "Silverhand123";

WiFiServer server(80);
WiFiClient activeClient;

#define RXD2 16
#define TXD2 17
#define SERVO_PIN 32

const int OPEN_ANGLE  = 0;
const int CLOSE_ANGLE = 180;

Servo handServo;

String uartString = "";
bool uartComplete = false;

void openHand() {
  handServo.write(OPEN_ANGLE);
  Serial.println("Action -> Opening hand");
  Serial2.println("ACK: opened");
}

void closeHand() {
  handServo.write(CLOSE_ANGLE);
  Serial.println("Action -> Closing hand");
  Serial2.println("ACK: closed");
}

void readSerial2() {
  while (Serial2.available()) {
    char inChar = (char)Serial2.read();
    if (inChar == '\n') {
      uartComplete = true;
    } else if (inChar != '\r') {
      uartString += inChar;
    }
  }
}

void setup() {
  Serial.begin(115200);
  Serial2.begin(9600, SERIAL_8N1, RXD2, TXD2);
  uartString.reserve(200);

  // Servo setup
  ESP32PWM::allocateTimer(0);
  handServo.setPeriodHertz(50);
  handServo.attach(SERVO_PIN, 500, 2400);
  handServo.write(OPEN_ANGLE);

  WiFi.mode(WIFI_AP);
  WiFi.softAP(apSSID, apPassword);
  Serial.print("SoftAP IP Address: ");
  Serial.println(WiFi.softAPIP());  // 192.168.4.1

  if (MDNS.begin("silverhand")) {
    Serial.println("mDNS responder started: silverhand.local");
  }

  server.begin();
  Serial.println("TCP Control Server listening on Port 80.");
}

void loop() {
  WiFiClient newClient = server.available();
  if (newClient) {
    activeClient = newClient;
    Serial.print("Java App Connected: ");
    Serial.println(activeClient.remoteIP());
  }

  if (activeClient && activeClient.connected() && activeClient.available() > 0) {
    String incoming = activeClient.readStringUntil('\n');
    incoming.trim();
    Serial.println("Received via Wi-Fi: " + incoming);

    int val = incoming.toInt();
    if (val == 2 || incoming == "close") {
      closeHand();
    } else if (val == 3 || incoming == "open") {
      openHand();
    }
  }

  readSerial2();
  if (uartComplete) {
    uartString.trim();
    Serial.println("Received via UART: " + uartString);

    if (uartString == "close") {
      closeHand();
    } else if (uartString == "open") {
      openHand();
    }

    uartString = "";
    uartComplete = false;
  }
}