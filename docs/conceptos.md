---
title: Conceptos
layout: default
nav_order: 5
---

# Conceptos clave

Glosario corto de los términos que vamos a usar en el taller. Si en algún momento te pierdes con una palabra, regrésate aquí.

---

## Arduino

Una placa con un microcontrolador (un chip que ejecuta código) y muchos pines para conectar sensores y actuadores. **El cerebro del robot.**

Lo programamos en un lenguaje basado en C++, pero no te preocupes: con unos pocos comandos puedes hacer un montón.

---

## Sketch

Así se le llama a un programa de Arduino. Es un archivo `.ino` que contiene dos funciones principales:

- `setup()` — se ejecuta **una vez** cuando enciendes el Arduino. Aquí configuras los pines.
- `loop()` — se ejecuta **una y otra vez** para siempre. Aquí va la lógica que se repite.

```cpp
void setup() {
  // configuración inicial
}

void loop() {
  // se repite por siempre
}
```

---

## Pin

Cada agujerito metálico en el borde del Arduino. Hay de varios tipos:

- **Digitales (D0–D13)** — sólo entienden dos valores: HIGH (5V) o LOW (0V). Como un interruptor.
- **PWM (los que tienen `~` al lado: D3, D5, D6, D9, D10, D11)** — pueden simular valores intermedios.
- **Analógicos (A0–A5)** — leen valores entre 0 y 5V (1024 niveles).
- **Alimentación (5V, 3.3V, GND, Vin)** — para darle electricidad a los componentes.

---

## HIGH y LOW

Los dos estados de un pin digital:
- **HIGH** = 5 voltios = "encendido" = 1.
- **LOW** = 0 voltios = "apagado" = 0.

---

## PWM (Pulse Width Modulation)

"Modulación por ancho de pulso". Es una manera tramposa de simular un voltaje intermedio entre 0V y 5V usando solo HIGH y LOW.

Imagínalo así: si prendes y apagas un foco muy rápido, parece que brilla a la mitad. PWM hace eso millones de veces por segundo.

En Arduino se usa con `analogWrite(pin, valor)` donde `valor` va de 0 (siempre apagado) a 255 (siempre encendido).

**Lo usamos para:** controlar la velocidad de los motores DC.

---

## Sensor

Un componente que **mide algo del mundo real** y lo convierte en una señal eléctrica que el Arduino puede leer.

Ejemplos: el HC-SR04 mide distancia; un termómetro digital mide temperatura; una cámara mide luz.

---

## Actuador

Lo opuesto al sensor. Un componente que **convierte señales eléctricas en acción física**.

Ejemplos: un motor (gira), un LED (brilla), un servo (rota a un ángulo), una bocina (suena).

---

## Driver

Un componente intermediario. El Arduino tiene poca fuerza eléctrica (solo unos 20 mA por pin). Los motores necesitan mucho más. El **driver** agarra la energía de una pila más grande y se la entrega al motor cuando el Arduino se lo pide.

**Analogía:** como una compuerta de agua. El Arduino aprieta un botoncito y la compuerta deja pasar un río de electricidad al motor.

---

## Puente H

Un tipo de driver que puede mandar corriente en **dos direcciones** distintas hacia un motor. Esto permite que el motor gire **al derecho o al revés** (adelante o atrás).

El L298N que usamos es un puente H doble: controla dos motores a la vez.

---

## Motor DC

Un motor que gira al recibir corriente directa (DC = Direct Current). La velocidad depende del voltaje; la dirección depende de la polaridad.

---

## Servo motor

Un motor especial que **gira a un ángulo exacto** (entre 0° y 180°) y se queda ahí. No gira vueltas completas — apunta.

Lo usamos como cuello para mover el sensor ultrasónico.

---

## Sensor ultrasónico

Un sensor que mide distancia mandando sonido que tú no escuchas (ultrasonido). El sonido rebota en un objeto, regresa, y el sensor mide cuánto tardó.

Como los murciélagos.

Fórmula: **distancia = (tiempo × velocidad_sonido) / 2**

Dividimos entre 2 porque el sonido viaja ida y vuelta.

---

## Serial Monitor

Una ventanita del Arduino IDE donde tu sketch puede imprimir mensajes. Súper útil para depurar (ver qué está pasando dentro del programa).

Se abre con **Herramientas → Monitor Serie** o el botón 🔍 en la esquina superior derecha.

---

## Resistencia

Un componente que limita la corriente. Lo usamos con LEDs para que no se quemen: el LED solo aguanta unos 20 mA, pero el pin del Arduino puede dar más.

Valor típico para LED indicador: **220 Ω**.
