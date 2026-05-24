# 🔴 Sistema de Detección de Movimiento y Alerta Visual · PIR + Arduino UNO

> Sistema embebido de bajo costo para detección de presencia humana en espacios delimitados, usando sensor infrarrojo pasivo HC-SR505 y LED rojo como actuador de alerta visual.

<div align="center">

![Arduino](https://img.shields.io/badge/Arduino-UNO-00979D?style=for-the-badge&logo=arduino&logoColor=white)
![Sensor](https://img.shields.io/badge/Sensor-PIR%20HC--SR505-red?style=for-the-badge)
![IDE](https://img.shields.io/badge/IDE-Arduino%202.3.8-teal?style=for-the-badge)
![Simulación](https://img.shields.io/badge/Simulación-Tinkercad-orange?style=for-the-badge)
![Estado](https://img.shields.io/badge/Estado-Funcional-brightgreen?style=for-the-badge)

</div>

---

## 📋 Tabla de Contenidos

- [Descripción del Proyecto](#-descripción-del-proyecto)
- [Problemática Abordada](#-problemática-abordada)
- [Arquitectura del Sistema](#-arquitectura-del-sistema)
- [Lista de Componentes](#-lista-de-componentes)
- [Diagrama de Conexiones](#-diagrama-de-conexiones)
- [Código Fuente](#-código-fuente)
- [Instrucciones de Uso](#-instrucciones-de-uso)
- [Resultados](#-resultados)
- [Limitaciones y Trabajo Futuro](#-limitaciones-y-trabajo-futuro)
- [Autores](#-autores)

---

## 📌 Descripción del Proyecto

Este proyecto implementa un **sistema embebido de detección de movimiento y alerta visual** desarrollado sobre la plataforma **Arduino UNO**. El sistema integra:

- Un **sensor PIR HC-SR505** que detecta variaciones en la radiación infrarroja emitida por cuerpos en movimiento dentro de un campo de hasta 3 m y 100°.
- Un **LED rojo** como actuador de alerta visual que se activa durante 2 segundos ante cada detección confirmada.
- Un **monitor serie** que registra los eventos en tiempo real como alerta secundaria.

El sistema fue verificado en dos etapas: primero mediante **simulación en Tinkercad** (con el sensor equivalente Parallax 555-28027) y luego mediante **construcción en hardware real**, confirmando funcionamiento correcto en ambos entornos.

---

## 🚨 Problemática Abordada

La vigilancia de espacios físicos ante el ingreso no autorizado de personas es una necesidad cotidiana en entornos domésticos, educativos, comerciales e industriales. Los sistemas de seguridad comerciales disponibles en el mercado presentan dos barreras principales:

1. **Costo elevado** que los hace inaccesibles para aplicaciones de pequeña escala.
2. **Poca adaptabilidad** a requerimientos específicos de cada entorno.

Este proyecto plantea una alternativa basada en sistemas embebidos de bajo costo, capaz de detectar presencia humana en una zona delimitada y generar una respuesta visual inmediata, siendo a la vez **reproducible, escalable y modificable** por cualquier persona con conocimientos básicos de electrónica.

---

## 🏗️ Arquitectura del Sistema

El sistema sigue un flujo de datos unidireccional compuesto por tres bloques funcionales:

```
┌─────────────────┐      Pin 2      ┌──────────────────┐      Pin 3      ┌──────────────┐
│  Sensor PIR     │ ─────────────▶  │   Arduino UNO    │ ─────────────▶  │  LED Rojo    │
│  HC-SR505       │                 │   ATmega328P     │                 │  + R 220 Ω   │
│  (Adquisición)  │                 │  (Procesamiento) │                 │  (Actuación) │
└─────────────────┘                 └──────────────────┘                 └──────────────┘
                                            │
                                          USB
                                            │
                                            ▼
                                   Monitor Serie (PC)
                                   (Alerta secundaria)
```

**Flujo lógico:**

1. El sensor PIR detecta variación de radiación infrarroja → emite señal HIGH.
2. El firmware verifica que la señal se mantenga HIGH durante **3 ciclos consecutivos** (filtro anti-falsas alarmas).
3. Si se confirma: el LED se enciende por 2 s y se imprime `"MOTION DETECTED!"` en el monitor serie.
4. Si no hay movimiento: el LED permanece apagado y se imprime `"Everything is quiet..."`.

---

## 🛒 Lista de Componentes

| # | Componente | Descripción | Cantidad |
|---|-----------|-------------|----------|
| 1 | **Arduino UNO** | Microcontrolador ATmega328P, 14 pines I/O, 16 MHz | 1 |
| 2 | **Sensor PIR HC-SR505** | Sensor infrarrojo pasivo, 4.5–20 V, rango ≤3 m, ángulo ≈100° | 1 |
| 3 | **LED Rojo** | Diodo emisor de luz rojo, Vf ≈ 2.0 V, If nominal = 20 mA | 1 |
| 4 | **Resistencia 220 Ω** | Limitadora de corriente del LED (If,real ≈ 13.6 mA) | 1 |
| 5 | **Protoboard 830 pts** | Base de montaje sin soldadura | 1 |
| 6 | **Cables Dupont** | Rojo, negro, naranja, amarillo y morado (M-M y M-H) | 5 |
| 7 | **Cable USB tipo B** | Conexión Arduino ↔ PC para programación y monitor serie | 1 |

### ¿Por qué el HC-SR505 y no otros sensores PIR?

| Característica | HC-SR501 | AM312 | **HC-SR505** ✅ |
|---|---|---|---|
| Tamaño | ~3.2×2.4 cm | Compacto | **~1.0×1.0 cm** |
| Tensión salida HIGH | 3.3 V | 3.3 V | **3.3 V** |
| Ajuste sensibilidad | Sí (potenciómetro) | No | No |
| Rango de detección | Hasta 7 m | Hasta 3 m | **Hasta 3 m** |
| Compatible 5V Arduino | ✅ | ⚠️ margen reducido | ✅ |
| Inserción en protoboard | ❌ requiere cables | ✅ | ✅ |

El HC-SR505 ofrece la mejor relación entre **simplicidad de integración, tamaño y adecuación** al caso de uso del proyecto.

---

## 🔌 Diagrama de Conexiones

### Tabla de conexiones

| Cable | Desde | Hasta | Función |
|-------|-------|-------|---------|
| 🔴 Rojo | Pin **5V** del Arduino | Pin **VCC** del HC-SR505 | Alimentación del sensor |
| ⚫ Negro | Pin **GND** del Arduino | Pin **GND** del HC-SR505 | Referencia del sensor |
| 🟠 Naranja | Pin **digital 2** del Arduino | Pin **OUT** del HC-SR505 | Señal de detección (entrada) |
| 🟡 Amarillo | Pin **digital 3** del Arduino | Resistencia 220 Ω → Ánodo LED | Señal de alerta (salida) |
| 🟣 Morado | Cátodo del LED | Pin **GND** del Arduino | Retorno de corriente |

### Cálculo de la resistencia limitadora

```
R_lim = (V_OH - V_F) / I_LED
R_lim = (5.0 V - 2.0 V) / 0.020 A = 150 Ω  →  Comercial: 220 Ω

I_real = (5.0 - 2.0) / 220 ≈ 13.6 mA  ✅ (< 40 mA límite del pin Arduino)
```

### Diagrama esquemático textual

```
Arduino UNO
┌─────────────┐
│         5V  ├──────────────────────── VCC ┐
│        GND  ├──────────────────────── GND ├── [HC-SR505]
│  Pin 2 (IN) ├──────────────────────── OUT ┘
│             │
│ Pin 3 (OUT) ├──── [220 Ω] ──── (+)LED(-) ──── GND
└─────────────┘
```

> 💡 **Nota de simulación:** En Tinkercad se utilizó el sensor **Parallax 555-28027** como equivalente funcional. Sus pines y especificaciones difieren del HC-SR505 real, pero opera bajo el mismo principio piroléctrico. El hardware real usa exclusivamente el HC-SR505.

---

## 💻 Código Fuente

```cpp
// ============================================================
//  Sistema de Detección de Movimiento PIR · Arduino UNO
//  Sensor: HC-SR505 | Actuador: LED Rojo 220Ω
//  Universidad de San Buenaventura · Bogotá, Colombia
// ============================================================

// --- Definición de pines ---
const int PIR_PIN = 2;   // Pin central del sensor → Pin Digital 2
const int LED_PIN = 3;   // Cable amarillo → Pin Digital 3 (LED alerta)

// --- Protección anti-falsas alarmas ---
// Requiere N lecturas HIGH consecutivas antes de activar la alerta.
// Filtra pulsos transitorios por temperatura, corrientes de aire, etc.
const int CONFIRM_THRESHOLD = 3;
int confirmCount = 0;

void setup() {
  Serial.begin(9600);              // Comunicación serial a 9600 baud
  pinMode(PIR_PIN, INPUT);         // Salida del PIR como entrada digital
  pinMode(LED_PIN, OUTPUT);        // LED de alerta como salida digital

  digitalWrite(LED_PIN, LOW);      // LED apagado durante calibración

  // El HC-SR505 necesita ~15 s para estabilizarse tras el encendido.
  // Omitir esta espera genera falsas detecciones al inicio.
  Serial.println("--- Waiting 15 seconds for sensor calibration ---");
  delay(15000);
  Serial.println("Sensor ready. Move your hand in front of it.");
}

void loop() {
  int sensorState = digitalRead(PIR_PIN);  // Leer estado lógico del PIR

  if (sensorState == HIGH) {
    confirmCount++;                          // Incrementar contador de confirmación
    if (confirmCount >= CONFIRM_THRESHOLD) {
      // Movimiento confirmado: N lecturas HIGH consecutivas recibidas
      Serial.println("MOTION DETECTED!");
      digitalWrite(LED_PIN, HIGH);           // Encender LED de alerta
      delay(2000);                           // Alerta activa 2 segundos
      confirmCount = 0;                      // Reiniciar contador tras alerta
    }
  } else {
    confirmCount = 0;                        // Reiniciar ante cualquier LOW
    Serial.println("Everything is quiet...");
    digitalWrite(LED_PIN, LOW);              // LED apagado
    delay(500);                              // Pausa entre lecturas en reposo
  }
}
```

### Decisiones de diseño clave

| Elemento | Valor | Justificación |
|----------|-------|---------------|
| `delay(15000)` en `setup()` | 15 s | Período de calibración obligatorio del HC-SR505 |
| `CONFIRM_THRESHOLD` | 3 lecturas | Filtra pulsos espurios sin comprometer tiempo de respuesta |
| `delay(2000)` | 2 s | Duración visible del LED sin bloquear el sistema |
| `delay(500)` en reposo | 500 ms | Reduce tráfico serial; latencia máxima de detección = 500 ms |
| `Serial.println()` | — | Log básico de actividad visible desde el IDE |

---

## 🚀 Instrucciones de Uso

### Requisitos previos

- [Arduino IDE 2.x](https://www.arduino.cc/en/software) instalado
- Driver USB-Serial para Arduino UNO (incluido en el IDE)
- Los componentes listados en la [sección anterior](#-lista-de-componentes)

### Paso 1 — Montar el circuito

1. Insertar el **HC-SR505** en la protoboard (sus 3 pines: VCC, GND, OUT).
2. Conectar los cables según la [tabla de conexiones](#tabla-de-conexiones).
3. Insertar el **LED rojo** en la protoboard con la resistencia de 220 Ω en serie con el ánodo.
4. Conectar el Arduino al PC mediante el **cable USB**.

### Paso 2 — Cargar el código

1. Abrir el **Arduino IDE**.
2. Copiar o abrir el archivo `deteccion_pir.ino` de este repositorio.
3. Seleccionar la placa: `Herramientas → Placa → Arduino UNO`.
4. Seleccionar el puerto: `Herramientas → Puerto → COMx` (Windows) o `/dev/ttyUSBx` (Linux/Mac).
5. Hacer clic en **→ Subir** (Upload).

### Paso 3 — Calibración inicial

> ⚠️ **Importante:** Al encender el sistema, el sensor necesita **15 segundos** para calibrarse. Durante este tiempo el LED permanecerá apagado y el monitor serie mostrará:
> ```
> --- Waiting 15 seconds for sensor calibration ---
> ```
> **No mover el sensor ni colocar objetos en su campo de visión durante este período.**

### Paso 4 — Monitorear el sistema

1. Abrir el **Monitor Serie** en el IDE: `Herramientas → Monitor Serie` o `Ctrl+Shift+M`.
2. Configurar la velocidad a **9600 baud**.
3. Una vez transcurridos los 15 s, el sistema comenzará a operar:

| Estado | LED | Mensaje en Monitor Serie |
|--------|-----|--------------------------|
| Calibrando | ⚫ Apagado | `--- Waiting 15 seconds for sensor calibration ---` |
| Reposo | ⚫ Apagado | `Everything is quiet...` |
| Movimiento detectado | 🔴 **Encendido (2 s)** | `MOTION DETECTED!` |

### Paso 5 — Probar la detección

- Acercar la mano al sensor dentro de un rango de **≤ 3 m** y ángulo de **≈ 100°**.
- El LED se encenderá y el monitor serie mostrará `MOTION DETECTED!`.
- Retirar la mano: el LED se apagará y el mensaje cambiará a `Everything is quiet...`.

---

## 📊 Resultados

### Entorno controlado (laboratorio cerrado)

| Escenario | Respuesta LED | Mensaje serial |
|-----------|---------------|----------------|
| Encendido (calibración) | ⚫ Apagado | `Waiting 15 s...` |
| Reposo (sin movimiento) | ⚫ Apagado | `Everything is quiet...` |
| Movimiento detectado | 🔴 Encendido 2 s | `MOTION DETECTED!` |
| Movimiento continuo | 🔴 Encendido sostenido | `MOTION DETECTED!` |
| Movimiento retirado | ⚫ Apagado tras 2 s | `Everything is quiet...` |

**Tasa de detección correcta: ≈ 100% · Falsas alarmas: ninguna**

### Entorno no controlado (pasillo con circulación)

Sin el filtro de confirmación → LED encendido de forma prácticamente continua.  
Con filtro de 3 lecturas consecutivas → Reducción significativa de falsas alarmas.

---

## ⚠️ Limitaciones y Trabajo Futuro

| Limitación actual | Posible mejora |
|-------------------|----------------|
| Sensibilidad no ajustable por hardware | Aumentar `CONFIRM_THRESHOLD` por software |
| Retardo fijo de 8 s en la salida del sensor | Usar HC-SR501 si se requiere ajuste externo |
| Sin memoria de eventos | Agregar módulo SD o EEPROM |
| Alerta solo visible en línea de visión | Agregar buzzer o módulo de notificación remota (Wi-Fi/GSM) |
| No discrimina fuente de calor | Fusionar con cámara o sensor adicional |

---

## 👥 Autores

| Nombre | Correo institucional |
|--------|---------------------|
| Juan Sebastian Garcia Valderrama | jsgarciav1@academia.usbbog.edu.co |
| Gabriela Rodriguez Lara | grodriguezl1@academia.usbbog.edu.co |
| John Alejandro Martin Galvis | jamarting@academia.usbbog.edu.co |

**Facultad de Ingeniería · Universidad de San Buenaventura · Bogotá, Colombia**

---

## 📄 Referencias

- [HC-SR505 Datasheet — Senba Sensing Technology](https://www.epitran.it/ebayDrive/datasheet/44.pdf)
- [Arduino UNO Rev3 Technical Specifications](https://docs.arduino.cc/hardware/uno-rev3/)
- [Parallax PIR Sensor 555-28027 Product Guide](https://www.parallax.com/package/pir-sensor-rev-b/)
- Fraden, J. — *Handbook of Modern Sensors*, 5th ed. Springer, 2016.

---

<div align="center">
  <sub>Proyecto de Circuitos Digitales · 2026</sub>
</div>
