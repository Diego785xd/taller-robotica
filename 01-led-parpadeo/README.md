# 01 · LED parpadeo

> Tu primer programa. Hacemos parpadear un LED.

## ¿Por qué empezamos con esto?

Antes de mover un robot, hay que entender la base: cómo el Arduino prende y apaga cosas. Un LED es la "cosa" más simple que se puede prender. Si dominas esto, todo lo demás es la misma idea con más componentes.

## Lo que aprendes

- La diferencia entre `setup()` y `loop()`.
- Cómo configurar un pin como salida con `pinMode`.
- Cómo prender (`HIGH`) y apagar (`LOW`) un pin con `digitalWrite`.
- Cómo hacer pausas con `delay`.

## Conexiones

**Versión fácil (sin cables):** no necesitas conectar nada. El Arduino UNO ya trae un LED integrado en el pin 13. Solo súbele el código y mira el LED amarillo cerca del puerto USB.

**Versión con LED externo:**

```
Arduino D13 ───[ resistencia 220 Ω ]───[ pata larga del LED (+) ]
Arduino GND ───────────────────────────[ pata corta del LED (-) ]
```

> La resistencia es importante: sin ella el LED se quema en segundos.

## Cómo cargarlo

1. Abre `01-led-parpadeo.ino` en Arduino IDE.
2. Selecciona la placa: **Herramientas → Placa → Arduino UNO**.
3. Selecciona el puerto: **Herramientas → Puerto → /dev/cu.usbmodem...** (en Mac) o **COM3, COM4...** (en Windows).
4. Aprieta el botón **→** (subir).

## Qué debería pasar

El LED del Arduino (cerca del pin 13) **parpadea** una vez por segundo: medio segundo prendido, medio segundo apagado.

Si no parpadea:
- Verifica que cargaste el sketch (la barra de estado dice "Subida completa").
- Mira que la placa seleccionada sea Arduino UNO.
- Aprieta el botón RESET de la placa.

## Retos extra

1. **Más rápido:** cambia los `delay(500)` por `delay(100)`. ¿Qué pasa?
2. **SOS en Morse:** haz que el LED parpadee 3 veces corto, 3 veces largo, 3 veces corto.
3. **Dos LEDs:** conecta un segundo LED al pin 12 y haz que se alternen (cuando uno prende, el otro se apaga).
