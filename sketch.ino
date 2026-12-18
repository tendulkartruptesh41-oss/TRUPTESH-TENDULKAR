
int buttonPin = 2;   
int buzzerPin = 8;    
int readyLed = 5;     
int ringLed = 6;      

int visitorCount = 0; 

void setup() {
  pinMode(buttonPin, INPUT_PULLUP);
  pinMode(buzzerPin, OUTPUT);
  pinMode(readyLed, OUTPUT);
  pinMode(ringLed, OUTPUT);

  Serial.begin(9600);
  Serial.println("Doorbell ready");
  digitalWrite(readyLed, HIGH);
}

void loop() {
  if (digitalRead(buttonPin) == LOW) {

    visitorCount = visitorCount + 1;

    Serial.print("Visitor number: ");
    Serial.println(visitorCount);

    digitalWrite(readyLed, LOW);
    digitalWrite(ringLed, HIGH);

    tone(buzzerPin, 659);
    delay(200);
    tone(buzzerPin, 523);
    delay(200);
    tone(buzzerPin, 587);
    delay(200);
    tone(buzzerPin, 392);
    delay(400);
    noTone(buzzerPin);

    digitalWrite(ringLed, LOW);
    digitalWrite(readyLed, HIGH);

    while (digitalRead(buttonPin) == LOW) {
    }
    delay(50);  
  }
}
