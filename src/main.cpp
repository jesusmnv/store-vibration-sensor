#include <Arduino.h>

// Definicion de pines
#define LED1_PIN 2
#define LED2_PIN 6
#define BUZZER_PIN 4
#define VIB_SENSOR1 3
#define VIB_SENSOR2 A5

// Umbral de deteccion de vibracion.
// En entradas digitales, 0 significa que cualquier activacion cuenta como vibracion.
#define VIB_THRESHOLD 0

void setup() {
  // Configura los LEDs como salidas.
  pinMode(LED1_PIN, OUTPUT);
  pinMode(LED2_PIN, OUTPUT);
  
  // Configura el buzzer como salida.
  pinMode(BUZZER_PIN, OUTPUT);
  
  // Configura los sensores como entradas con resistencia pull-up interna.
  pinMode(VIB_SENSOR1, INPUT_PULLUP);
  pinMode(VIB_SENSOR2, INPUT_PULLUP);
  
  // Inicia la comunicacion serial para monitoreo y depuracion.
  Serial.begin(9600);
}

void loop() {
  // Lee el estado de los sensores.
  // En digital: 0 = sin vibracion, 1 = vibracion detectada.
  int vib1 = digitalRead(VIB_SENSOR1);
  int vib2 = digitalRead(VIB_SENSOR2);  // A5 se usa como entrada digital.
  
  // Invierte la logica porque INPUT_PULLUP deja HIGH en reposo y LOW cuando se activa.
  vib1 = !vib1;  // LOW al activarse = vibracion detectada.
  vib2 = !vib2;
  
  // Muestra el estado de ambos sensores en el monitor serial.
  Serial.print("Sensor de vibracion 1: ");
  Serial.print(vib1);
  Serial.print(" | Sensor de vibracion 2: ");
  Serial.println(vib2);
  
  // Activa LED1 y el buzzer cuando el sensor 1 detecta vibracion.
  if (vib1 > VIB_THRESHOLD) {
    digitalWrite(LED1_PIN, HIGH);
    tone(BUZZER_PIN, 1000); // Tono de 1 kHz para el sensor 1.
  } else {
    digitalWrite(LED1_PIN, LOW);
  }
  
  // Activa LED2 y el buzzer cuando el sensor 2 detecta vibracion.
  // Nota: LED2 podria no comportarse como se espera si el diagrama tiene conflictos de pines.
  if (vib2 > VIB_THRESHOLD) {
    digitalWrite(LED2_PIN, HIGH);
    tone(BUZZER_PIN, 1500); // Tono de 1.5 kHz para el sensor 2.
  } else {
    digitalWrite(LED2_PIN, LOW);
  }
  
  // Apaga el buzzer cuando ningun sensor esta activo.
  if (vib1 <= VIB_THRESHOLD && vib2 <= VIB_THRESHOLD) {
    noTone(BUZZER_PIN);
  }
  
  // Pequena pausa para no saturar el monitor serial.
  delay(500);
}
