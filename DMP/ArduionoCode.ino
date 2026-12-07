volatile bool buttonClosePressed = false;
volatile bool buttonOpenPressed = false;

unsigned long lastCloseTime = 0;
unsigned long lastOpenTime = 0;
const unsigned long debounceDelay = 200;

void setup() {
  Serial.begin(9600);

  pinMode(2, INPUT_PULLUP);
  pinMode(3, INPUT_PULLUP);

  attachInterrupt(digitalPinToInterrupt(2), sendCloseHand, FALLING);
  attachInterrupt(digitalPinToInterrupt(3), sendOpenHand, FALLING);
}

void loop() {
  if (buttonClosePressed) {
    buttonClosePressed = false;
    if (millis() - lastCloseTime > debounceDelay) {
      lastCloseTime = millis();
      Serial.println("close");
    }
  }

  if (buttonOpenPressed) {
    buttonOpenPressed = false;
    if (millis() - lastOpenTime > debounceDelay) {
      lastOpenTime = millis();
      Serial.println("open");
    }
  }
}

void sendCloseHand() {
  buttonClosePressed = true;
}

void sendOpenHand() {
  buttonOpenPressed = true;
}