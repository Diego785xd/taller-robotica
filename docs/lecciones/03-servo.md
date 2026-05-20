---
title: 03 · Servo SG90
layout: default
parent: Lecciones
nav_order: 3
---

# 03 · Servo SG90
{: .no_toc }

> El cuello del robot. Lo usamos para mover el sensor ultrasónico hacia donde queremos "mirar".

[Ver el sketch en GitHub](https://github.com/Diego785xd/taller-robotica/blob/main/03-servo/03-servo.ino){: .btn .btn-primary }

<details open markdown="block">
  <summary>Contenido</summary>
  {: .text-delta }
- TOC
{:toc}
</details>

## ¿Qué hace un servo distinto a un motor DC?

| Motor DC | Servo |
|----------|-------|
| Gira y gira sin parar | Va a un ángulo y se queda ahí |
| Sin retroalimentación de posición | Sabe en qué ángulo está |
| Controlas velocidad (PWM básico) | Controlas posición (0° a 180°) |
| Necesita driver para corrientes altas | Puedes conectarlo directo al Arduino |

Por eso un servo es perfecto para mover algo a una **posición específica**, como apuntar el sensor a 0°, 90° y 180°.

## Lo que aprendes

- Cómo usar la librería `Servo` (ya viene con Arduino IDE)
- La diferencia entre `motor.write(velocidad)` y `servo.write(angulo)`
- Cómo hacer un barrido suave con un `for`

## Conexiones

El servo SG90 tiene **tres cables**:

| Cable | Color típico | Conecta a |
|-------|--------------|-----------|
| Señal | Naranja o amarillo | Arduino **D10** |
| VCC (+) | Rojo | Arduino **5V** |
| GND (−) | Café o negro | Arduino **GND** |

> Si tu servo se "tartamudea" o el Arduino se reinicia, el servo está consumiendo demasiada corriente del pin 5V. Aliméntalo aparte (pero mantén el GND común con el Arduino).

## El sketch (lo esencial)

```cpp
#include <Servo.h>

Servo cuello;
#define SERVO_PIN 10

void setup() {
  cuello.attach(SERVO_PIN);
  cuello.write(90);   // centrado
}

void loop() {
  cuello.write(0);    // derecha
  delay(1000);
  cuello.write(90);   // frente
  delay(1000);
  cuello.write(180);  // izquierda
  delay(1000);
}
```

## Qué debería pasar

El servo hace una secuencia:

1. Gira a 180° (izquierda)
2. Vuelve a 90° (centro)
3. Gira a 0° (derecha)
4. Vuelve a 90°
5. Hace un barrido suave de 0° → 180°
6. Hace el barrido de regreso
7. Pausa y repite

Abre el **Monitor Serie** a 9600 baudios para ver qué está haciendo en cada momento.

## Diagnóstico

| Síntoma | Causa probable |
|---------|----------------|
| No se mueve nada | Revisa los 3 cables. La señal va a D10, no a 5V o GND. |
| Solo "vibra" | Falta corriente. Aliméntalo aparte o usa una pila menos descargada. |
| Se mueve raro | Confirma que estás usando un SG90 (otros servos tienen rangos distintos). |

## Retos extra

1. **Barrido rapidísimo:** cambia `delay(50)` por `delay(10)`. ¿Se siente diferente?
2. **Servo aleatorio:** haz que cada segundo vaya a un ángulo al azar. Pista: usa `random(0, 181)`.
3. **LED testigo:** prende un LED externo cuando el servo esté en 90° y apágalo en otro ángulo.

---

[← Anterior: 02 · Motor DC](./02-motor-dc){: .btn }
[Siguiente: 04 · Sensor →](./04-sensor-ultrasonico){: .btn .btn-primary }
