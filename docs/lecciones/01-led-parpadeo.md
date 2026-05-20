---
title: 01 · LED parpadeo
layout: default
parent: Lecciones
nav_order: 1
---

# 01 · LED parpadeo
{: .no_toc }

> Tu primer programa. Hacemos parpadear un LED.

[Ver el sketch en GitHub](https://github.com/Diego785xd/taller-robotica/blob/main/01-led-parpadeo/01-led-parpadeo.ino){: .btn .btn-primary }

<details open markdown="block">
  <summary>Contenido</summary>
  {: .text-delta }
- TOC
{:toc}
</details>

## ¿Por qué empezamos con esto?

Antes de mover un robot, hay que entender la base: cómo el Arduino prende y apaga cosas. Un LED es la "cosa" más simple que se puede prender. Si dominas esto, todo lo demás es la misma idea con más componentes.

## Lo que aprendes

- La diferencia entre `setup()` y `loop()`
- Cómo configurar un pin como salida con `pinMode`
- Cómo prender (`HIGH`) y apagar (`LOW`) un pin con `digitalWrite`
- Cómo hacer pausas con `delay`

## Conexiones

**Versión fácil (sin cables):** no necesitas conectar nada. El Arduino UNO ya trae un LED integrado en el pin 13. Solo sube el código y mira el LED amarillo cerca del puerto USB.

**Versión con LED externo:**

```
Arduino D13 ──[ resistencia 220 Ω ]──[ pata larga del LED (+) ]
Arduino GND ─────────────────────────[ pata corta del LED (-) ]
```

> La resistencia es importante: sin ella el LED se quema en segundos.

## El sketch

```cpp
#define LED_PIN 13

void setup() {
  pinMode(LED_PIN, OUTPUT);
}

void loop() {
  digitalWrite(LED_PIN, HIGH);   // prende
  delay(500);                     // espera 500 ms
  digitalWrite(LED_PIN, LOW);    // apaga
  delay(500);
}
```

## Cómo cargarlo

1. Abre `01-led-parpadeo.ino` en Arduino IDE.
2. Selecciona la placa: **Herramientas → Placa → Arduino UNO**.
3. Selecciona el puerto: **Herramientas → Puerto → /dev/cu.usbmodem...** (Mac) o **COM3, COM4...** (Windows).
4. Aprieta el botón **→** (subir).

## Qué debería pasar

El LED del Arduino (cerca del pin 13) parpadea una vez por segundo: medio segundo prendido, medio segundo apagado.

## Diagnóstico

| Síntoma | Causa probable |
|---------|----------------|
| No parpadea | La placa o el puerto no están bien seleccionados |
| El IDE dice "no se puede abrir el puerto" | El cable USB es solo de carga, no de datos |
| Sube pero nada | Aprieta el botón RESET de la placa |

## Retos extra

1. **Más rápido:** cambia los `delay(500)` por `delay(100)`. ¿Qué pasa?
2. **SOS en Morse:** haz que el LED parpadee 3 veces corto, 3 veces largo, 3 veces corto.
3. **Dos LEDs:** conecta un segundo LED al pin 12 y haz que se alternen (cuando uno prende, el otro se apaga).

---

[Siguiente: 02 · Motor DC →](./02-motor-dc){: .btn .btn-primary }
