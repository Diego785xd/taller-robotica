---
title: Pinout
layout: default
nav_order: 3
---

# Pinout — Cómo conectar todo al Arduino

Mantén estas conexiones en **todas** las lecciones. Si las cambias, vas a tener que actualizar los `#define` en los sketches.

## Tabla maestra

| Pin Arduino | Componente | Función |
|-------------|------------|---------|
| **D5**  | L298N — ENA | PWM motor izquierdo (velocidad) |
| **D6**  | L298N — ENB | PWM motor derecho (velocidad) |
| **D7**  | L298N — IN1 | Sentido motor izquierdo |
| **D8**  | L298N — IN2 | Sentido motor izquierdo |
| **D9**  | L298N — IN3 | Sentido motor derecho |
| **D10** | Servo SG90 — Signal | Señal de control del servo |
| **D11** | L298N — IN4 | Sentido motor derecho |
| **D12** | HC-SR04 — TRIG | Disparo del ultrasonido |
| **D13** | HC-SR04 — ECHO | Recepción del eco |
| **5V**  | HC-SR04, Servo, L298N (lógica) | Alimentación |
| **GND** | Todos | Tierra común |

> **Importante:** el GND de la pila de 9V (que alimenta los motores por el L298N) debe conectarse al GND del Arduino. Sin esa "tierra común" el L298N no entiende las señales del Arduino.

## Diagrama de bloques

```
                  ┌──────────────────┐
                  │   Arduino UNO    │
                  │                  │
   D5 ──PWM──────►│ ENA          IN1 │──────► L298N IN1
   D6 ──PWM──────►│ ENB          IN2 │──────► L298N IN2
   D7 ───────────►│ IN1          IN3 │──────► L298N IN3
   D8 ───────────►│ IN2          IN4 │──────► L298N IN4
   D9 ───────────►│ IN3              │
  D11 ───────────►│ IN4              │
                  │                  │
  D10 ───────────►│ Servo signal     │──────► Servo SG90
                  │                  │
  D12 ───────────►│ TRIG             │──────► HC-SR04 TRIG
  D13 ◄───────────│ ECHO             │◄───── HC-SR04 ECHO
                  │                  │
   5V ───────────►│ VCC común        │
  GND ───────────►│ GND común        │
                  └──────────────────┘
                            │
                       ┌────┴────┐
                       │  L298N  │
                       │         │──► Motor izquierdo (OUT1/OUT2)
                       │         │──► Motor derecho   (OUT3/OUT4)
                       └────┬────┘
                            │
                       Pila 9V ▲
```

## Notas importantes

- **No alimentes los motores desde el pin 5V del Arduino.** El Arduino no aguanta la corriente y se reinicia. Los motores van por la pila de 9V conectada al L298N.
- **El servo SG90 sí puede ir al 5V del Arduino** (consume poco). Si lo notas tartamudear, considera alimentarlo aparte.
- **Si los motores giran al revés**, intercambia los cables OUT1 ↔ OUT2 del L298N (o IN1 ↔ IN2 en el código). No es un error, es solo polaridad.
