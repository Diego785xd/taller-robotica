---
title: 04 · Sensor ultrasónico
layout: default
parent: Lecciones
nav_order: 4
---

# 04 · Sensor ultrasónico HC-SR04
{: .no_toc }

> Los ojos del robot. No usa luz: usa sonido que tú no escuchas.

[Ver el sketch en GitHub](https://github.com/Diego785xd/taller-robotica/blob/main/04-sensor-ultrasonico/04-sensor-ultrasonico.ino){: .btn .btn-primary }

<details open markdown="block">
  <summary>Contenido</summary>
  {: .text-delta }
- TOC
{:toc}
</details>

## ¿Cómo funciona?

Igual que un murciélago:

1. El sensor emite un chillido ultrasónico (a 40 kHz, demasiado agudo para que lo oigamos).
2. El sonido viaja hasta chocar con un objeto.
3. Rebota y regresa.
4. El sensor mide cuánto tiempo tardó el viaje (ida + vuelta).
5. Con ese tiempo calculamos la distancia.

La fórmula:

```
distancia = (tiempo × velocidad_del_sonido) / 2
```

Dividimos entre 2 porque el sonido viajó dos veces la distancia (ida y vuelta).

Para los curiosos: la velocidad del sonido en aire es ~343 m/s, o sea 0.0343 cm/μs. Si el sonido tardó 1000 μs en ir y volver, recorrió 34.3 cm en total → el objeto está a 17.15 cm.

## Lo que aprendes

- Cómo poner un pin como `INPUT` (entrada)
- Cómo medir tiempo con `pulseIn()`
- Cómo imprimir datos en el **Monitor Serie** para depurar
- Por qué siempre dividimos entre 2 la distancia

## Conexiones

El HC-SR04 tiene **4 pines**:

| Pin sensor | Conecta a |
|------------|-----------|
| VCC  | Arduino **5V** |
| TRIG | Arduino **D12** |
| ECHO | Arduino **D13** |
| GND  | Arduino **GND** |

## El sketch (lo esencial)

```cpp
#define TRIG 12
#define ECHO 13

void setup() {
  Serial.begin(9600);
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);
}

long medirDistancia() {
  digitalWrite(TRIG, LOW);  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH); delayMicroseconds(10);
  digitalWrite(TRIG, LOW);

  long duracion = pulseIn(ECHO, HIGH, 30000);
  if (duracion == 0) return 400;
  return duracion / 58;   // cm
}
```

## Qué debería pasar

En el Monitor Serie verás una línea cada 200 ms:

```
Distancia: 32 cm
Distancia: 31 cm
Distancia: 30 cm
Distancia: 18 cm   ← acercas la mano
Distancia: 9 cm
Distancia: 6 cm
```

Acerca y aleja la mano enfrente del sensor. Los números deberían bajar y subir.

## Rango útil

- **Mínimo:** ~2 cm. Más cerca y no logra distinguir el eco.
- **Máximo:** ~400 cm en teoría, en la práctica ~200 cm en interiores.
- **Ángulo de detección:** ~15° de cono. Por eso lo montamos sobre un servo: para "voltear a ver" a otros lados.

## Diagnóstico

| Síntoma | Causa probable |
|---------|----------------|
| Siempre marca 400 cm | El eco no regresa. ¿TRIG en D12 y ECHO en D13? (no al revés) |
| Marca cero o números locos | Cables cruzados o un cable suelto |
| Sensor caliente | Lo conectaste al revés (VCC ↔ GND). Desconecta rápido. |

## Retos extra

1. **Más rápido:** baja el `delay(200)` a `delay(50)`. ¿Las lecturas se sienten más vivas?
2. **Alarma de proximidad:** prende un LED cuando la distancia sea menor a 20 cm.
3. **Filtro anti-ruido:** toma 5 lecturas seguidas, súmalas y divide entre 5 antes de imprimir.

---

[← Anterior: 03 · Servo](./03-servo){: .btn }
[Siguiente: 05 · Robot completo →](./05-robot-completo){: .btn .btn-primary }
