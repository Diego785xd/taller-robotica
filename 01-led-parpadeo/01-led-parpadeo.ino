/*
 * Lección 01 — LED parpadeo
 * ─────────────────────────
 * Tu primer programa de Arduino: prender y apagar un LED.
 *
 * Si no tienes un LED externo, no pasa nada: el Arduino UNO trae
 * un LED integrado conectado al pin 13 que va a parpadear también.
 *
 * Lo que aprendes:
 *   - Qué es setup() y qué es loop()
 *   - Cómo decirle a un pin que sea salida (pinMode)
 *   - Cómo prender y apagar un pin (digitalWrite)
 *   - Cómo hacer pausas (delay)
 */

#define LED_PIN 13   // Pin donde está conectado el LED

void setup() {
  // setup() se ejecuta UNA SOLA VEZ cuando el Arduino arranca.
  // Aquí configuramos el pin 13 como SALIDA, porque queremos
  // mandarle electricidad al LED (no leerla).
  pinMode(LED_PIN, OUTPUT);
}

void loop() {
  // loop() se ejecuta UNA Y OTRA VEZ, por siempre.
  // Cada vuelta hacemos: prender → esperar → apagar → esperar.

  digitalWrite(LED_PIN, HIGH);  // Prende el LED (manda 5V al pin)
  delay(500);                    // Espera medio segundo (500 ms)

  digitalWrite(LED_PIN, LOW);   // Apaga el LED (manda 0V al pin)
  delay(500);                    // Espera medio segundo
}

/*
 * Reto extra:
 *   1. Cambia los delay(500) a delay(100). ¿Qué pasa?
 *   2. Haz que el LED haga "SOS" en código Morse: 3 cortos, 3 largos, 3 cortos.
 *   3. Conecta un LED externo al pin 12 y haz que parpadee al mismo tiempo.
 */
