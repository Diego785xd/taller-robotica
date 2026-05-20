# 05 · Robot evasor de obstáculos

> El proyecto final. Aquí juntamos motores + servo + sensor para que el robot se mueva solo y esquive obstáculos.

## El ciclo de la robótica

Todo lo que sigue lo vimos por separado en las lecciones anteriores. Ahora lo conectamos en el patrón clásico de robótica:

```
   ┌─────────────┐     ┌─────────────┐     ┌─────────────┐
   │  DETECTAR   │ ──► │   DECIDIR   │ ──► │   ACTUAR    │
   │ (HC-SR04 +  │     │  (¿libre o  │     │ (motores +  │
   │   servo)    │     │ bloqueado?) │     │   L298N)    │
   └─────────────┘     └─────────────┘     └─────────────┘
          ▲                                       │
          └───────────────────────────────────────┘
                       se repite por siempre
```

Cada vuelta del `loop()`:

1. **Detecta:** mide la distancia al frente.
2. **Decide:**
   - Si hay camino libre → seguir.
   - Si hay obstáculo cerca → mirar izquierda y derecha, comparar.
3. **Actúa:** avanza, gira al lado más libre, o retrocede si está encerrado.

## Conexiones

Es la **suma** de las lecciones 02, 03 y 04. Si seguiste el pinout del repo, ya está todo conectado.

| Pin Arduino | Componente |
|-------------|------------|
| D5  | L298N ENA (PWM motor izq) |
| D6  | L298N ENB (PWM motor der) |
| D7  | L298N IN1 |
| D8  | L298N IN2 |
| D9  | L298N IN3 |
| D10 | Servo señal |
| D11 | L298N IN4 |
| D12 | HC-SR04 TRIG |
| D13 | HC-SR04 ECHO |

Ver detalles en [`docs/pinout.md`](../docs/pinout.md).

## Cómo cargarlo

⚠️ **Levanta el robot del piso** antes de subir el código. Cuando arranque va a empezar a moverse solo y se puede ir.

1. Abre `05-robot-completo.ino` en Arduino IDE.
2. Sube el sketch.
3. Abre el **Monitor Serie** a 9600 baudios para ver qué está pensando el robot.
4. Cuando todo se vea bien, **pon el robot en el piso** y observa.

## Qué debería pasar

- El robot avanza derecho.
- Cuando algo se le acerca a menos de 25 cm, se detiene.
- El cuello (servo) voltea a la izquierda, mide; voltea a la derecha, mide.
- Compara las dos distancias.
- Gira hacia el lado con más espacio.
- Si los dos lados están bloqueados, retrocede tantito.
- Repite.

En el Monitor Serie deberías ver algo así:

```
Robot evasor iniciando...
¡Listo, arrancamos!
Distancia al frente: 87 cm
Distancia al frente: 65 cm
Distancia al frente: 42 cm
Distancia al frente: 22 cm
¡Obstáculo! Decidiendo hacia dónde girar...
Izquierda: 80 cm  |  Derecha: 15 cm
→ Giro a la izquierda
Distancia al frente: 75 cm
...
```

## Ajustes que puedes cambiar

Arriba del `setup()` están las constantes que determinan el comportamiento. Cámbialas y observa:

```cpp
#define VELOCIDAD 180          // 0-255. Más alto = más rápido
#define DISTANCIA_LIMITE 25    // cm a los que frena. Más alto = más miedoso
```

| Síntoma | Qué cambiar |
|---------|-------------|
| Choca antes de frenar | Sube `DISTANCIA_LIMITE` a 30 o 35 |
| Frena demasiado lejos | Baja `DISTANCIA_LIMITE` a 15-20 |
| Va muy lento | Sube `VELOCIDAD` (no más de 220 con pila baja) |
| Patina al arrancar | Baja `VELOCIDAD` a 150 |
| Gira poco/mucho | Cambia el `delay(400)` después de los giros |

## Diagnóstico

| Problema | Causa probable |
|----------|----------------|
| No avanza, solo gira el cuello | Los motores no tienen energía. ¿Conectaste la pila de 9V? |
| Avanza pero el cuello no se mueve | Revisa el cable de señal del servo (D10) |
| Mide siempre 400 cm | Sensor mal conectado: TRIG en D12, ECHO en D13 |
| Gira siempre al mismo lado | Las dos lecturas (izq/der) están saliendo iguales — quizás un motor está más débil. Limpia las ruedas, revisa pila. |
| El Arduino se reinicia constantemente | Estás alimentando los motores desde el 5V del Arduino. **No.** Usa la pila externa por el L298N. |

## Retos extra

1. **Más curioso:** baja `DISTANCIA_LIMITE` a 15. ¿Choca más? ¿Por qué?
2. **Triple mirada:** después de girar, vuelve a medir al frente antes de avanzar. Así no avanza ciego.
3. **Pita el peligro:** agrega un buzzer al pin 4 y haz que pite cuando esté en modo evasión.
4. **Visión amplia:** además de mirar a 0° / 90° / 180°, agrega mediciones diagonales (45° y 135°) y elige el ángulo con MÁS espacio.
5. **Reflejo de retroceso:** si la distancia al frente baja de 10 cm, retrocede medio segundo sin medir nada — más rápido que el ciclo normal.
