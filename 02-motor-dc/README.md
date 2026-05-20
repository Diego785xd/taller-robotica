# 02 · Motor DC con L298N

> Hacemos girar las ruedas: adelante, atrás, y giros. Aquí nace el "robot".

## ¿Por qué el L298N?

El Arduino UNO no tiene fuerza eléctrica para mover motores. Si tratas de conectar un motor directo a un pin, el Arduino se reinicia (o se quema). El **L298N** es un intermediario: jala energía de la pila de 9V y se la pasa al motor cuando el Arduino lo manda.

> Es como una **compuerta de agua**: el Arduino aprieta un botoncito y la compuerta deja pasar el río de electricidad.

## Lo que aprendes

- Cómo el L298N maneja **dirección** (IN1, IN2 para un motor) y **velocidad** (ENA con PWM).
- Por qué necesitamos dos pines de dirección por motor.
- Cómo coordinar dos motores para que el robot vaya recto, gire, o se detenga.

## Conexiones

| L298N | Arduino | Función |
|-------|---------|---------|
| ENA   | D5      | Velocidad motor izquierdo (PWM) |
| IN1   | D7      | Dirección motor izquierdo |
| IN2   | D8      | Dirección motor izquierdo |
| IN3   | D9      | Dirección motor derecho |
| IN4   | D11     | Dirección motor derecho |
| ENB   | D6      | Velocidad motor derecho (PWM) |
| GND   | GND     | **Tierra común — indispensable** |
| +12V (VCC motores) | (+) pila 9V | Energía para los motores |
| GND (motores) | (−) pila 9V | |

**Motores:**
- Motor izquierdo → OUT1 y OUT2 del L298N
- Motor derecho → OUT3 y OUT4 del L298N

> Si el motor gira al revés de lo que esperabas, simplemente intercambia los dos cables del motor en el L298N. No es un bug, es polaridad.

## Cómo cargarlo

⚠️ **Antes de subir el código, levanta el robot del piso** (ponlo encima de una caja o una pila de libros). Cuando se prenda va a empezar a girar las ruedas, y si está en el suelo se va a ir a pasear.

1. Abre `02-motor-dc.ino` en Arduino IDE.
2. Sube el sketch.
3. Conecta la pila de 9V al L298N.

## Qué debería pasar

El robot ejecuta esta secuencia en bucle:

1. Avanza 2 segundos
2. Se detiene 1 segundo
3. Retrocede 2 segundos
4. Se detiene 1 segundo
5. Gira a la derecha 1 segundo
6. Gira a la izquierda 1 segundo
7. Pausa larga (3 s) y repite

## Diagnóstico

- **No se mueve nada:** ¿Conectaste la pila de 9V al L298N? ¿Está el GND del Arduino unido al GND del L298N?
- **Solo se mueve un motor:** revisa que el cable del motor inactivo esté bien metido en OUT3/OUT4.
- **Se mueve al revés:** intercambia los dos cables de ese motor en el L298N.
- **El Arduino se reinicia:** estás intentando alimentar los motores desde el pin 5V. **No.** Los motores van por la pila externa.

## Retos extra

1. **Más despacio:** cambia `#define VELOCIDAD 200` a `100`. ¿Aún se mueve? ¿Y con `50`?
2. **El robot bailarín:** haz una función `bailar()` que combine giros, avances y pausas.
3. **Arranque suave:** crea una función que arranque desde velocidad 0 y vaya subiendo hasta 200 (usa un `for` con `analogWrite`).
