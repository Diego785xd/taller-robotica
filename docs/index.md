---
title: Inicio
layout: default
nav_order: 1
description: "Curso paso a paso de Arduino para secundaria"
permalink: /
---

# Taller de Robótica
{: .fs-9 }

Del LED que parpadea al robot que esquiva obstáculos. Un curso paso a paso de Arduino para estudiantes de **secundaria (12-15 años)** sin experiencia previa.
{: .fs-6 .fw-300 }

[Empezar lección 01](./lecciones/01-led-parpadeo){: .btn .btn-primary .fs-5 .mb-4 .mb-md-0 .mr-2 }
[Código en GitHub](https://github.com/Diego785xd/taller-robotica){: .btn .fs-5 .mb-4 .mb-md-0 }

---

## ¿Qué vas a construir?

Un robot móvil que **detecta**, **decide** y **actúa** por sí solo:

```
   ┌────────────┐    ┌────────────┐    ┌────────────┐
   │ DETECTAR   │ ─► │  DECIDIR   │ ─► │  ACTUAR    │
   │ ¿hay algo? │    │ ¿hacia    │     │ avanza,    │
   │            │    │  dónde?   │     │ gira       │
   └────────────┘    └────────────┘    └────────────┘
         ▲                                    │
         └────────────────────────────────────┘
                     una y otra vez
```

Ese es el ciclo de la robótica. Lo vas a entender no por una explicación abstracta — sino **armándolo con tus manos**.

---

## ¿Cómo se aprende aquí?

No tiramos todo el código encima. Cada lección agrega un pedacito:

| Lección | Qué aprendes | Tiempo |
|--------:|--------------|--------|
| [**01 · LED parpadeo**](./lecciones/01-led-parpadeo)         | Tu primer programa: `setup()`, `loop()`, prender un LED      | 15 min |
| [**02 · Motor DC**](./lecciones/02-motor-dc)                 | Mover las ruedas con el driver L298N + PWM                  | 30 min |
| [**03 · Servo SG90**](./lecciones/03-servo)                  | Cuello que apunta el sensor a 0°, 90°, 180°                  | 20 min |
| [**04 · Sensor ultrasónico**](./lecciones/04-sensor-ultrasonico) | "Ver" sin ojos: medir distancia con sonido               | 25 min |
| [**05 · Robot completo**](./lecciones/05-robot-completo)     | Integrar todo: el robot esquiva solo                         | 45 min |

Total: **~2 horas y media** repartido en sesiones cortas. Cada lección tiene su sketch listo, sus conexiones explicadas y retos extra para los que terminen rápido.

---

## Referencia rápida

¿Te perdiste con un cable o un concepto? Aquí está todo:

- 🔌 [Pinout](./pinout) — qué se conecta dónde en el Arduino
- 🛒 [Materiales](./materiales) — lista de compra con costos en MXN
- 📖 [Conceptos](./conceptos) — glosario: PWM, puente H, sensor, actuador…

---

## Antes de empezar

1. Instala el [Arduino IDE](https://www.arduino.cc/en/software) (gratis, multi-plataforma).
2. Conecta el Arduino UNO con un cable USB **de datos** (algunos cables solo cargan).
3. En el IDE selecciona: **Herramientas → Placa → Arduino UNO**, y luego el **Puerto** correcto.

Si te trabas, [revisa los conceptos básicos](./conceptos) o pregunta a tu instructor.

---

## Créditos

Material desarrollado para el taller de robótica del **Tec de Monterrey Campus Estado de México**, carrera de Ingeniería en Robótica y Sistemas Digitales.

Equipo 3 · Diego Pérez Rossi · Emiliano Moreno Gómez · Saúl Caballero Castor · Roberd Otoniel Meza Sainz.
