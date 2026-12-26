#include <Servo.h>

#define TRIG_PIN 2
#define ECHO_PIN 3
#define SERVO_PIN 9

Servo floare;

int pozInchisa =160;     // regleaza dupa floare
int pozDeschisa =40;  // regleaza dupa floare

long durata;
int distanta;

bool deschisa = false;

void setup() {
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  floare.attach(SERVO_PIN);
  floare.write(pozInchisa);

  Serial.begin(9600);
}

void loop() {
  distanta = citesteDistanta();

  if (distanta > 0 && distanta < 20 && !deschisa) {
    miscaServo(pozInchisa, pozDeschisa, 3000); // 3 secunde
    deschisa = true;
  }

  if ((distanta >= 20 || distanta == 0) && deschisa) {
    miscaServo(pozDeschisa, pozInchisa, 3000); // 3 secunde
    deschisa = false;
  }

  delay(100);
}

// ---------- FUNCTII ----------

int citesteDistanta() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long d = pulseIn(ECHO_PIN, HIGH, 30000);
  if (d == 0) return 0;

  return d * 0.034 / 2;
}

void miscaServo(int start, int stop, int timpTotal) {
  int pasi = abs(stop - start);
  if (pasi == 0) return;

  int delayPas = timpTotal / pasi;

  if (start < stop) {
    for (int p = start; p <= stop; p++) {
      floare.write(p);
      delay(delayPas);
    }
  } else {
    for (int p = start; p >= stop; p--) {
      floare.write(p);
      delay(delayPas);
    }
  }
}
