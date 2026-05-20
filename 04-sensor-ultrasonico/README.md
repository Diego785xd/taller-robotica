# 04 · Sensor ultrasónico HC-SR04

> Los ojos del robot. No usa luz: usa sonido que tú no escuchas.

## ¿Cómo funciona?

Igual que un murciélago:

1. El sensor emite un chillido ultrasónico (a 40 kHz, demasiado agudo para que lo oigamos).
2. El sonido viaja hasta chocar con un objeto.
3. Rebota y regresa.
4. El sensor mide cuánto tiempo tardó el viaje (ida + vuelta).
5. Con ese tiempo calculamos la distancia.

La fórmula es:

```
distancia = (tiempo × velocidad_del_sonido) / 2
```

Dividimos entre 2 porque el sonido viajó dos veces la distancia (ida y vuelta).

Para los curiosos: la velocidad del sonido en aire es ~343 m/s. Eso es 0.0343 cm/μs. Si el sonido tardó 1000 μs en ir y volver, recorrió 34.3 cm en total → el objeto está a 17.15 cm.

## Lo que aprendes

- Cómo poner un pin como `INPUT` (entrada).
- Cómo medir tiempo con `pulseIn()`.
- Cómo imprimir datos en el **Monitor Serie** para depurar.
- Por qué siempre dividimos entre 2 la distancia (ida y vuelta).

## Conexiones

El HC-SR04 tiene **4 pines**:

| Pin sensor | Conecta a |
|------------|-----------|
| VCC  | Arduino **5V** |
| TRIG | Arduino **D12** |
| ECHO | Arduino **D13** |
| GND  | Arduino **GND** |

> ⚠️ Algunos HC-SR04 son sensibles al ruido eléctrico. Si tus lecturas son raras, asegúrate de tener un GND común y cables cortos.

## Cómo cargarlo

1. Abre `04-sensor-ultrasonico.ino` en Arduino IDE.
2. Sube el sketch.
3. Abre el **Monitor Serie** (🔍) a **9600** baudios.

## Qué debería pasar

En el Monitor Serie vas a ver una línea cada 200 ms:

```
Distancia: 32 cm
Distancia: 31 cm
Distancia: 30 cm
Distancia: 18 cm   ← acercas la mano
Distancia: 9 cm
Distancia: 6 cm
```

Acerca y aleja la mano enfrente del sensor. Los números deberían bajar y subir.

## Diagnóstico

- **Siempre marca 400 cm:** el eco no está regresando. Confirma que TRIG va a D12 y ECHO a D13 (no al revés).
- **Marca cero o números locos:** los cables están cruzados o un cable está suelto.
- **El sensor está caliente:** lo conectaste al revés (VCC con GND). Desconéctalo rápido y verifica.

## Rango útil

- **Mínimo:** ~2 cm. Más cerca y no logra distinguir el eco.
- **Máximo:** ~400 cm en teoría, en la práctica ~200 cm en interiores.
- **Ángulo de detección:** ~15° de cono. Por eso lo montamos sobre un servo: para "voltear a ver" a otros lados.

## Retos extra

1. **Más rápido:** baja el `delay(200)` a `delay(50)`. ¿Las lecturas se sienten más vivas?
2. **Alarma de proximidad:** prende un LED cuando la distancia sea menor a 20 cm.
3. **Filtro anti-ruido:** toma 5 lecturas seguidas, súmalas y divide entre 5 antes de imprimir.
