---
title: 02 · Motor DC
layout: default
parent: Lecciones
nav_order: 2
---

# 02 · Motor DC con L298N
{: .no_toc }

> Hacemos girar las ruedas: adelante, atrás, y giros. Aquí nace el "robot".

[Ver el sketch en GitHub](https://github.com/Diego785xd/taller-robotica/blob/main/02-motor-dc/02-motor-dc.ino){: .btn .btn-primary }

<details open markdown="block">
  <summary>Contenido</summary>
  {: .text-delta }
- TOC
{:toc}
</details>

## ¿Por qué el L298N?

El Arduino UNO no tiene fuerza eléctrica para mover motores. Si tratas de conectar un motor directo a un pin, el Arduino se reinicia (o se quema). El **L298N** es un intermediario: jala energía de la pila de 9V y se la pasa al motor cuando el Arduino lo manda.

> Es como una **compuerta de agua**: el Arduino aprieta un botoncito y la compuerta deja pasar el río de electricidad.

## Lo que aprendes

- Cómo el L298N maneja **dirección** (IN1, IN2 para un motor) y **velocidad** (ENA con PWM)
- Por qué necesitamos dos pines de dirección por motor
- Cómo coordinar dos motores para que el robot vaya recto, gire, o se detenga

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

> Si el motor gira al revés de lo que esperabas, intercambia los dos cables del motor en el L298N. No es un bug — es polaridad.

## El sketch (resumido)

```cpp
#define ENA 5
#define IN1 7
#define IN2 8
#define IN3 9
#define IN4 11
#define ENB 6
#define VELOCIDAD 200

void adelante() {
  digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);
  analogWrite(ENA, VELOCIDAD);
  analogWrite(ENB, VELOCIDAD);
}
```

Las funciones `atras()`, `girarDerecha()`, `girarIzquierda()` y `alto()` son la misma idea con los pines en diferentes combinaciones. Ve el sketch completo en GitHub.

## Cómo cargarlo

> ⚠️ **Levanta el robot del piso antes de subir** — ponlo encima de una caja o pila de libros. Cuando arranque va a empezar a girar las ruedas.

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

| Síntoma | Causa probable |
|---------|----------------|
| No se mueve nada | ¿Conectaste la pila de 9V al L298N? ¿GND del Arduino unido al GND del L298N? |
| Solo se mueve un motor | Cable del motor inactivo mal metido en OUT3/OUT4 |
| Se mueve al revés | Intercambia los dos cables de ese motor en el L298N |
| El Arduino se reinicia | Estás alimentando motores desde el pin 5V. **No.** Usa pila externa por el L298N. |

## Retos extra

1. **Más despacio:** cambia `#define VELOCIDAD 200` a `100`. ¿Aún se mueve? ¿Y con `50`?
2. **El robot bailarín:** haz una función `bailar()` que combine giros, avances y pausas.
3. **Arranque suave:** crea una función que arranque desde velocidad 0 y vaya subiendo hasta 200 (usa un `for` con `analogWrite`).

---

[← Anterior: 01 · LED](./01-led-parpadeo){: .btn }
[Siguiente: 03 · Servo →](./03-servo){: .btn .btn-primary }
