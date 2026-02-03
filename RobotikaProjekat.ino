#include <Servo.h>

Servo rampa;

// Ultrazvučni senzori
const int trig1 = 2;
const int echo1 = 3;
const int trig2 = 4;
const int echo2 = 5;
int brojMesta= 10;


// LED lampice
const int redLED = 11;    // crvena = zatvoreno
const int greenLED = 12;  // zelena = otvoreno

// Parametri
const int threshold = 15; // cm, vozilo unutar 15cm se detektuje

bool Ulaz = false;
bool Izlaz = false;
bool podigniRampu = false;

long distanceMeasure(int trig, int echo) {
  digitalWrite(trig, LOW);
  delayMicroseconds(2);
  digitalWrite(trig, HIGH);
  delayMicroseconds(10);
  digitalWrite(trig, LOW);

  long duration = pulseIn(echo, HIGH, 30000);
  long distance = duration * 0.034 / 2;
  return distance;
}

// Prosto detektovanje vozila
bool voziloJeTu(int trig, int echo) {
  long d = distanceMeasure(trig, echo);
  return (d > 0 && d < threshold);
}

// Provera strane ulaza/izlaza
void proveriStranu(bool senzor1, bool senzor2) {
  if (senzor1 && !Ulaz) {
    Izlaz = true;
    brojMesta--;
    podigniRampu = true;
  } else if (senzor2 && !Izlaz) {
    Ulaz = true;
    brojMesta++;
    podigniRampu = true;
  }

  // Ako oba senzora ne detektuju vozilo, rampa se spušta
  if (!senzor1 && !senzor2) {
    podigniRampu = false;
    Ulaz = false;
    Izlaz = false;
    
  }
}

void setup() {
  pinMode(trig1, OUTPUT);
  pinMode(echo1, INPUT);
  pinMode(trig2, OUTPUT);
  pinMode(echo2, INPUT);

  pinMode(redLED, OUTPUT);
  pinMode(greenLED, OUTPUT);

  rampa.attach(9);
  rampa.write(-90); // zatvorena

  // LED status
  digitalWrite(redLED, HIGH);   // crvena = zatvoreno
  digitalWrite(greenLED, LOW);  // zelena = ugašena

  Serial.begin(9600);
  Serial.println("Sistem spreman!");
}

void loop() {
  bool senzor1 = voziloJeTu(trig1, echo1);
  bool senzor2 = voziloJeTu(trig2, echo2);

  proveriStranu(senzor1, senzor2);
  Serial.println(brojMesta);

  if (podigniRampu) {
    digitalWrite(redLED, LOW);    // crvena ugasi
    digitalWrite(greenLED, HIGH); // zelena svetli
    rampa.write(-90);              // podigni rampu
    delay(500);                   // čekaj pola sekunde
  } else {
    rampa.write(90);               // spusti rampu
    digitalWrite(redLED, HIGH);   // crvena svetli
    digitalWrite(greenLED, LOW);  // zelena ugasi
  }
}
