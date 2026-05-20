/*
 * Lección 02 — Motor DC con driver L298N
 * ──────────────────────────────────────
 * Hacemos girar dos motores: adelante, atrás, alto. También
 * controlamos la velocidad con PWM.
 *
 * El L298N es un "puente H": un componente que toma la energía
 * de la pila grande (9V) y se la pasa al motor cuando el
 * Arduino se lo pide. Como una compuerta de agua.
 *
 * Lo que aprendes:
 *   - Cómo controlar la dirección de un motor DC
 *   - Cómo controlar la velocidad con analogWrite (PWM)
 *   - Cómo coordinar dos motores para mover el robot
 */

// Pines del motor IZQUIERDO (motor A en el L298N)
#define ENA 5    // PWM — controla la velocidad
#define IN1 7    // Dirección
#define IN2 8    // Dirección

// Pines del motor DERECHO (motor B en el L298N)
#define ENB 6    // PWM — controla la velocidad
#define IN3 9    // Dirección
#define IN4 11   // Dirección

// Velocidad del 0 al 255. 200 es un buen valor para empezar:
// los motores arrancan bien y el robot no sale volando.
#define VELOCIDAD 200

void setup() {
  // Todos los pines del L298N son SALIDAS desde el Arduino
  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(ENB, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  // Por seguridad, arrancamos con todo apagado
  alto();
}

void loop() {
  // Hacemos una pequeña demostración de movimientos
  adelante();
  delay(2000);   // 2 segundos hacia adelante

  alto();
  delay(1000);

  atras();
  delay(2000);   // 2 segundos hacia atrás

  alto();
  delay(1000);

  girarDerecha();
  delay(1000);

  girarIzquierda();
  delay(1000);

  alto();
  delay(3000);   // pausa larga antes de repetir
}

// ─── Funciones de movimiento ─────────────────────────────

void adelante() {
  // Motor izquierdo: IN1=HIGH, IN2=LOW → gira hacia adelante
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  // Motor derecho: IN3=HIGH, IN4=LOW → gira hacia adelante
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  // Aplicamos la velocidad a ambos motores
  analogWrite(ENA, VELOCIDAD);
  analogWrite(ENB, VELOCIDAD);
}

void atras() {
  // Invertimos los pines de dirección → motor gira al revés
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  analogWrite(ENA, VELOCIDAD);
  analogWrite(ENB, VELOCIDAD);
}

void girarDerecha() {
  // Izquierdo adelante, derecho atrás → el robot pivotea a la derecha
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  analogWrite(ENA, VELOCIDAD);
  analogWrite(ENB, VELOCIDAD);
}

void girarIzquierda() {
  // Derecho adelante, izquierdo atrás → pivotea a la izquierda
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  analogWrite(ENA, VELOCIDAD);
  analogWrite(ENB, VELOCIDAD);
}

void alto() {
  // Apagamos las salidas PWM → los motores se detienen
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

/*
 * Reto extra:
 *   1. Cambia VELOCIDAD a 100. ¿El robot se mueve? ¿Cambia algo?
 *   2. Haz que el robot baile: gire 360° y luego avance.
 *   3. Crea una función avanzarLento() que arranque despacio
 *      y vaya acelerando (usa un for con analogWrite).
 */
