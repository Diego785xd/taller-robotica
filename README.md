# Taller de Robótica · Arduino para Secundaria

Repositorio del taller donde armamos paso a paso un **robot evasor de obstáculos** con Arduino UNO. Está pensado para estudiantes de secundaria (12–15 años) sin experiencia previa en programación ni electrónica.

La idea es simple: en lugar de tirar todo el código encima de un jalón, vamos a entender **cada componente por separado** y al final los **integramos** en un solo robot que detecta obstáculos y los esquiva.

---

## ¿Cómo está organizado este repo?

Cada carpeta es una lección. Se llevan en orden — cada una agrega un pedacito sobre la anterior.

| # | Carpeta | Qué aprendes |
|---|---------|--------------|
| 01 | [`01-led-parpadeo`](./01-led-parpadeo) | Tu primer programa: prender y apagar un LED. Aquí entiendes `setup()`, `loop()` y `pinMode`. |
| 02 | [`02-motor-dc`](./02-motor-dc) | Hacer girar las ruedas usando el driver L298N. Adelante, atrás y control de velocidad con PWM. |
| 03 | [`03-servo`](./03-servo) | Mover el servo SG90 a ángulos exactos: 0°, 90°, 180°. Lo usaremos como "cuello" del sensor. |
| 04 | [`04-sensor-ultrasonico`](./04-sensor-ultrasonico) | Medir distancia con el HC-SR04. Cómo "ver" sin ojos, usando sonido. |
| 05 | [`05-robot-completo`](./05-robot-completo) | **Integración final:** el robot junta todo y esquiva obstáculos solo. |

Cada carpeta trae:

- Un sketch `.ino` listo para abrir en Arduino IDE.
- Un `README.md` que explica qué hace el código, cómo conectarlo y qué deberías ver.

---

## Antes de empezar

1. Instala el [Arduino IDE](https://www.arduino.cc/en/software) (gratis).
2. Conecta tu Arduino UNO con el cable USB.
3. En el IDE selecciona **Herramientas → Placa → Arduino UNO** y el **puerto** correcto.

> ¿No te aparece el puerto? Revisa que el cable sea de datos (algunos cables sólo cargan).

---

## Materiales

Lista completa en [`docs/materiales.md`](./docs/materiales.md). Resumen:

- 1× Arduino UNO
- 1× Driver L298N (puente H)
- 2× Motor DC con sus llantas (chasis 2WD)
- 1× Servo SG90
- 1× Sensor ultrasónico HC-SR04
- 1× Pila de 9V con clip
- Cables jumper macho-macho y macho-hembra
- 1× LED y 1× resistencia 220 Ω (para la lección 01)

---

## Pinout

Los pines del Arduino que vamos a usar están en [`docs/pinout.md`](./docs/pinout.md). Mantén ese pinout consistente en todas las lecciones — así no tienes que recablear entre una y otra.

---

## Conceptos

¿Qué es PWM? ¿Qué es un puente H? ¿Por qué los servos son distintos a los motores normales? Todo eso vive en [`docs/conceptos.md`](./docs/conceptos.md).

---

## Crédito

Material desarrollado para el taller de robótica del Tec de Monterrey Campus Estado de México (Ingeniería en Robótica y Sistemas Digitales).
