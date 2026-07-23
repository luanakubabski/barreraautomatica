#include <Servo.h>

Servo barrera;

int trig = 6;
int echo = 7;

void setup() {
  barrera.attach(9);   // servo en pin 9
  pinMode(trig, OUTPUT);
  pinMode(echo, INPUT);
  Serial.begin(9600);
}

void loop() {
  long duracion;
  int distancia;

  // Enviar pulso al sensor
  digitalWrite(trig, LOW);
  delayMicroseconds(2);

  digitalWrite(trig, HIGH);
  delayMicroseconds(10);
  digitalWrite(trig, LOW);

  // Recibir rebote
  duracion = pulseIn(echo, HIGH);

  // Calcular distancia
  distancia = duracion * 0.034 / 2;

  Serial.print("Distancia: ");
  Serial.println(distancia);

  // Abrir o cerrar barrera
  if (distancia < 20) {
    barrera.write(90);   // abre
  } else {
    barrera.write(0);    // cierra
  }

  delay(500);
}