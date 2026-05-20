/*
 * Lección 05 — Robot evasor de obstáculos
 * ───────────────────────────────────────
 * El proyecto final. Juntamos todo lo aprendido:
 *
 *   • Motores DC + L298N      → de la lección 02
 *   • Servo SG90              → de la lección 03
 *   • Sensor ultrasónico      → de la lección 04
 *
 * El robot avanza solo. Cuando detecta algo cerca:
 *   1. Se detiene.
 *   2. Mira a la izquierda y mide la distancia.
 *   3. Mira a la derecha y mide la distancia.
 *   4. Gira hacia el lado con más espacio.
 *   5. Vuelve a avanzar.
 *
 * Es el ciclo clásico: DETECTAR → DECIDIR → ACTUAR.
 */

#include <Servo.h>

// ─── Motores (lección 02) ────────────────────────────────
#define ENA 5
#define IN1 7
#define IN2 8
#define IN3 9
#define IN4 11
#define ENB 6
#define VELOCIDAD 180   // velocidad de crucero (0-255)

// ─── Servo (lección 03) ──────────────────────────────────
#define SERVO_PIN 10
Servo cuello;

// ─── Sensor ultrasónico (lección 04) ─────────────────────
#define TRIG 12
#define ECHO 13

// ─── Reglas de decisión ──────────────────────────────────
#define DISTANCIA_LIMITE 25   // si hay algo a menos de 25 cm, frena
#define ANGULO_FRENTE    90
#define ANGULO_DERECHA   20
#define ANGULO_IZQUIERDA 160

void setup() {
  Serial.begin(9600);
  Serial.println("Robot evasor iniciando...");

  // Motores como salida
  pinMode(ENA, OUTPUT); pinMode(ENB, OUTPUT);
  pinMode(IN1, OUTPUT); pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT); pinMode(IN4, OUTPUT);

  // Sensor: TRIG sale, ECHO entra
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);

  // Servo en posición frente
  cuello.attach(SERVO_PIN);
  cuello.write(ANGULO_FRENTE);

  alto();
  delay(1500);   // medio respiro antes de arrancar
  Serial.println("¡Listo, arrancamos!");
}

void loop() {
  // 1. DETECTAR: ¿hay algo cerca al frente?
  long d = medirDistancia();
  Serial.print("Distancia al frente: "); Serial.print(d); Serial.println(" cm");

  if (d > DISTANCIA_LIMITE) {
    // Camino libre → seguimos adelante
    adelante();
  } else {
    // Obstáculo cerca → entramos al modo evasión
    Serial.println("¡Obstáculo! Decidiendo hacia dónde girar...");
    alto();
    delay(300);

    long distIzq = mirarYMedir(ANGULO_IZQUIERDA);
    long distDer = mirarYMedir(ANGULO_DERECHA);

    // Regresamos la mirada al frente para no avanzar "ciegos"
    cuello.write(ANGULO_FRENTE);
    delay(300);

    Serial.print("Izquierda: "); Serial.print(distIzq);
    Serial.print(" cm  |  Derecha: "); Serial.print(distDer);
    Serial.println(" cm");

    if (distIzq > distDer) {
      Serial.println("→ Giro a la izquierda");
      girarIzquierda();
    } else {
      Serial.println("→ Giro a la derecha");
      girarDerecha();
    }
    delay(400);   // tiempo de giro

    // Si ambos lados están bloqueados, retrocede tantito
    if (distIzq < DISTANCIA_LIMITE && distDer < DISTANCIA_LIMITE) {
      Serial.println("Encerrado. Retrocedo.");
      atras();
      delay(500);
    }
  }
}

// ─── Sensor ─────────────────────────────────────────────

long medirDistancia() {
  digitalWrite(TRIG, LOW);  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH); delayMicroseconds(10);
  digitalWrite(TRIG, LOW);

  long duracion = pulseIn(ECHO, HIGH, 30000);
  if (duracion == 0) return 400;     // nada detectado → muy lejos
  return duracion / 58;
}

long mirarYMedir(int angulo) {
  cuello.write(angulo);
  delay(350);            // dale tiempo al servo para llegar
  long d = medirDistancia();
  return d;
}

// ─── Motores ────────────────────────────────────────────

void adelante() {
  digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);
  analogWrite(ENA, VELOCIDAD); analogWrite(ENB, VELOCIDAD);
}

void atras() {
  digitalWrite(IN1, LOW);  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);  digitalWrite(IN4, HIGH);
  analogWrite(ENA, VELOCIDAD); analogWrite(ENB, VELOCIDAD);
}

void girarDerecha() {
  digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);  digitalWrite(IN4, HIGH);
  analogWrite(ENA, VELOCIDAD); analogWrite(ENB, VELOCIDAD);
}

void girarIzquierda() {
  digitalWrite(IN1, LOW);  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);
  analogWrite(ENA, VELOCIDAD); analogWrite(ENB, VELOCIDAD);
}

void alto() {
  analogWrite(ENA, 0); analogWrite(ENB, 0);
  digitalWrite(IN1, LOW); digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW); digitalWrite(IN4, LOW);
}

/*
 * Retos extra:
 *   1. Cambia DISTANCIA_LIMITE a 15. ¿El robot se acerca más a los
 *      obstáculos? ¿En qué casos eso es peligroso?
 *   2. Agrega una tercera medición al frente justo después del giro,
 *      antes de seguir avanzando.
 *   3. Suma un buzzer y haz que pite cuando detecte un obstáculo.
 *   4. Haz que el robot también mida diagonalmente (45° y 135°), no
 *      solo 0° / 90° / 180°.
 */
