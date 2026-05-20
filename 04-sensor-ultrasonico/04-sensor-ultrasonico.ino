/*
 * Lección 04 — Sensor ultrasónico HC-SR04
 * ───────────────────────────────────────
 * Medimos la distancia a un objeto usando sonido que no se escucha.
 *
 * Cómo funciona:
 *   1. Le mandamos un pulso al pin TRIG (10 microsegundos en HIGH).
 *   2. El sensor dispara un chillido ultrasónico hacia adelante.
 *   3. Ese sonido rebota en un objeto y regresa.
 *   4. El sensor levanta el pin ECHO durante todo el tiempo que
 *      el sonido estuvo viajando (ida + vuelta).
 *   5. Medimos ese tiempo con pulseIn() y calculamos la distancia.
 *
 *   distancia = (tiempo × velocidad_del_sonido) / 2
 *   velocidad del sonido ≈ 343 m/s = 0.0343 cm/μs
 *   ⇒ distancia_cm = tiempo_us × 0.0343 / 2 = tiempo_us / 58.3
 *
 * Lo que aprendes:
 *   - Cómo configurar un pin como ENTRADA (INPUT)
 *   - Cómo medir tiempo con pulseIn()
 *   - Cómo imprimir en el Monitor Serie
 */

#define TRIG 12
#define ECHO 13

void setup() {
  Serial.begin(9600);
  pinMode(TRIG, OUTPUT);  // El TRIG lo controlamos nosotros
  pinMode(ECHO, INPUT);   // El ECHO lo lee el Arduino
}

void loop() {
  long distancia = medirDistancia();

  Serial.print("Distancia: ");
  Serial.print(distancia);
  Serial.println(" cm");

  delay(200);   // Una medición cada 200 ms (5 veces por segundo)
}

long medirDistancia() {
  // 1. Mandamos un pulso de 10 microsegundos al TRIG
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);

  // 2. Medimos cuánto tarda en regresar el eco (en microsegundos).
  //    pulseIn() espera a que el ECHO suba a HIGH y mide cuánto
  //    permanece en HIGH antes de volver a LOW.
  long duracion = pulseIn(ECHO, HIGH, 30000);  // timeout: 30 ms

  // 3. Si no hubo eco (timeout), pulseIn devuelve 0. Reportamos
  //    una distancia grande para indicar "nada cerca".
  if (duracion == 0) return 400;

  // 4. Convertimos a centímetros
  long distanciaCm = duracion / 58;

  return distanciaCm;
}

/*
 * Reto extra:
 *   1. Cambia el delay(200) por delay(50). ¿Las mediciones se sienten
 *      más responsivas?
 *   2. Haz que un LED se prenda cuando la distancia sea menor a 20 cm
 *      (alerta de obstáculo cercano).
 *   3. Promedia 5 mediciones antes de imprimirlas — esto reduce ruido.
 */
