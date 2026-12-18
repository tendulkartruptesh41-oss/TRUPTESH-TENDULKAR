int ldrPin = A0;
int pirPin = 2;
int switchPin = 4;
int alertLed = 6;
int buzzerPin = 8;
int roomLed = 9;

int darkLevel = 500;

void setup() {
  pinMode(pirPin, INPUT);
  pinMode(switchPin, INPUT_PULLUP);
  pinMode(alertLed, OUTPUT);
  pinMode(buzzerPin, OUTPUT);
  pinMode(roomLed, OUTPUT);

  Serial.begin(9600);
  Serial.println("Smart Room-Light System Started");
}

void loop() {
  int ldrValue = analogRead(ldrPin);
  int motion = digitalRead(pirPin);
  int security = digitalRead(switchPin);

  if (ldrValue > darkLevel && motion == HIGH) {
    digitalWrite(roomLed, HIGH);
  } else {
    digitalWrite(roomLed, LOW);
  }

  if (security == LOW && motion == HIGH) {
    digitalWrite(alertLed, HIGH);
    tone(buzzerPin, 1000);
  } else {
    digitalWrite(alertLed, LOW);
    noTone(buzzerPin);
  }

  Serial.print("LDR = ");
  Serial.print(ldrValue);
  Serial.print("  Motion = ");
  Serial.print(motion);
  Serial.print("  Security = ");
  if (security == LOW) {
    Serial.println("ON");
  } else {
    Serial.println("OFF");
  }

  delay(500);
}
