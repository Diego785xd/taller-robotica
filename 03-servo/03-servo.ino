/*
 * Lección 03 — Servo SG90
 * ───────────────────────
 * Movemos el servo a posiciones exactas. El servo no gira y gira
 * como un motor normal: rota a un ángulo específico (entre 0° y 180°)
 * y se queda ahí. Por eso es perfecto para mover el sensor
 * ultrasónico como si fuera la cabeza del robot.
 *
 * Lo que aprendes:
 *   - Cómo usar la librería Servo de Arduino
 *   - Diferencia entre un servo y un motor DC
 *   - Cómo "barrer" todo el rango de ángulos
 */

#include <Servo.h>   // Librería oficial de Arduino — ya viene instalada

Servo cuello;        // Creamos un objeto "Servo" llamado cuello

#define SERVO_PIN 10 // Pin donde conectamos la señal del servo

void setup() {
  Serial.begin(9600);              // Para imprimir los ángulos
  cuello.attach(SERVO_PIN);        // Le decimos al objeto qué pin usar

  // Lo centramos al arrancar
  cuello.write(90);
  delay(500);
}

void loop() {
  // ── Demo 1: posiciones fijas ────────────────────────────
  Serial.println("Mirando a la izquierda (180°)");
  cuello.write(180);
  delay(1000);

  Serial.println("Mirando al frente (90°)");
  cuello.write(90);
  delay(1000);

  Serial.println("Mirando a la derecha (0°)");
  cuello.write(0);
  delay(1000);

  Serial.println("Mirando al frente otra vez");
  cuello.write(90);
  delay(1000);

  // ── Demo 2: barrido suave ───────────────────────────────
  Serial.println("Barrido lento de derecha a izquierda...");
  for (int angulo = 0; angulo <= 180; angulo += 5) {
    cuello.write(angulo);
    delay(50);
  }

  Serial.println("Barrido de regreso...");
  for (int angulo = 180; angulo >= 0; angulo -= 5) {
    cuello.write(angulo);
    delay(50);
  }

  delay(1000);  // Pausa antes de repetir todo
}

/*
 * Reto extra:
 *   1. Cambia el delay(50) del barrido por delay(10). ¿Qué pasa?
 *   2. Haz que el servo siga un patrón aleatorio: cada segundo
 *      vaya a un ángulo distinto (usa la función random(0, 181)).
 *   3. Conecta un LED al pin 12 y haz que prenda cuando el servo
 *      esté en 90° y se apague cuando esté en otra parte.
 */
