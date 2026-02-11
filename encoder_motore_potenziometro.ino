const int buttonPin = 8;
const int ledPin = 13; 
const int motorpin = 9;
const int potPin = A0; 
const int sensorPin = 2; 

const float diametroRuota = 0.028; 
const int foriEncoder = 20;        

volatile int impulsi = 0; 
unsigned long tempoInizio;
int lastval = 0;
int motorActive = 0;

void conta() {
  impulsi++;
}

void setup() {
  Serial.begin(9600);
  pinMode(ledPin, OUTPUT);
  pinMode(motorpin, OUTPUT);
  pinMode(buttonPin, INPUT);
  pinMode(sensorPin, INPUT_PULLUP); 
  
  attachInterrupt(digitalPinToInterrupt(sensorPin), conta, FALLING);
  tempoInizio = millis();
}

void loop() {
  int buttonState = digitalRead(buttonPin);
  if (buttonState == HIGH && lastval == LOW) {
    motorActive = !motorActive;
    delay(50);
  }
  lastval = buttonState;

  if (motorActive) {
    digitalWrite(ledPin, HIGH);
    int speed = map(analogRead(potPin), 0, 1023, 0, 255);
    analogWrite(motorpin, speed);
  } else {
    digitalWrite(ledPin, LOW);
    analogWrite(motorpin, 0);
  }

  if (millis() - tempoInizio >= 1000) {
    noInterrupts(); 
    int impulsiCopiati = impulsi;
    impulsi = 0;
    interrupts(); 

    float rpm = (impulsiCopiati * 60.0) / foriEncoder; 
    float circonferenza = diametroRuota * 3.1415;
    float kmh = (rpm * circonferenza * 60.0) / 1000.0;

    Serial.print("RPM: ");
    Serial.print(rpm);
    Serial.print(" | ");
    Serial.print(kmh);
    Serial.println(" km/h");

    tempoInizio = millis();
  }
}