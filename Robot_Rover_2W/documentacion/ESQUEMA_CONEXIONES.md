# Esquema de Conexiones - Robot Rover 2W

## Diagrama de Pines Arduino

```
                    ARDUINO UNO
                ┌──────────────────┐
        RESET ──┤1             GND 28├──── GND (Común)
         3.3V ──┤2             AREF29├──── (no usar)
         5V ───┤3          A0   30├──── Sensor LDR Izquierda
         GND ──┤4          A1   31├──── Sensor LDR Derecha
         GND ──┤5          A2   32├──── (no usar)
         VIN ──┤6          A3   33├──── (no usar)
                ├7 PWM          A4   34├──── (no usar)
                ├8 PWM          A5   35├──── (no usar)
                ├9 PWM          GND 16├──── GND (Común)
         PWM ──┤10            TX0 17├──── (Comunicación)
         PWM ──┤11            RX1 18├──── (Comunicación)
         PWM ──┤12             GND 19├──── GND (Común)
           ──┤13              GND 20├──── GND (Común)
                ├14 (TX3)      VCC 21├──── 5V
           ──┤15 (RX3)           ├──────┐
           ──┤16 (TX1)           │      │
           ──┤17 (RX1)           │      │
           ──┤18 (SDA)           │      │
           ──┤19 (SCL)           │      │
```

## Conexión Detallada del Módulo L298N

```
        L298N DRIVER
    ┌─────────────────────────┐
    │ IN1  IN2  +12V GND  OUT1│
    │  │    │    │    │     │ ◄─── Motor Izquierdo
    │ IN3  IN4  +5V  GND  OUT2│
    │  │    │    │    │     │ ◄─── Motor Derecho
    └─────────────────────────┘

CONEXIONES L298N:
- IN1 ────────────► Arduino Pin 2  (Motor Izq Dirección)
- IN2 ────────────► Arduino Pin 3  (Motor Izq PWM)
- IN3 ────────────► Arduino Pin 4  (Motor Der Dirección)
- IN4 ────────────► Arduino Pin 9  (Motor Der PWM)
- +12V ───────────► Batería (+)
- GND ────────────► Batería (-) Y Arduino GND
- OUT1 ───────────► Motor Izquerdo Terminal 1
- OUT2 ───────────► Motor Izquerdo Terminal 2
- OUT3 ───────────► Motor Derecho Terminal 1
- OUT4 ───────────► Motor Derecho Terminal 2
- +5V OUT ────────► Arduino 5V (opcional, regulator integrado)
```

## Conexión Sensor Ultrasónico HC-SR04

```
    HC-SR04 SENSOR
    ┌─────────────┐
    │ VCC GND TRIG│ECHO
    │  │   │   │   │
    └──┼───┼───┼───┘
       │   │   │
       5V GND  │
       │   │   │
    Arduino:
    - VCC ──► 5V
    - GND ──► GND (Común)
    - TRIG ─► Pin 7
    - ECHO ─► Pin 8
```

## Conexión Sensores LDR (Seguidor de Línea)

```
    SENSOR LDR IZQUIERDA
    ┌─────────────┐
    │    LDR      │
    │  ───▯───    │ ◄─── Fotoresistor 5mm
    │  │       │  │
    └──┼───────┼──┘
       │       │
       5V     10kΩ (Resistencia Pull-Down)
       │       │
       ├───┬───┤
           │
           ├─► Arduino A0 (Entrada Analógica)
           │
          GND

    SENSOR LDR DERECHA
    (Mismo esquema)
           │
           ├─► Arduino A1 (Entrada Analógica)
```

## Conexión Completa en Breadboard

```
LÍNEA 5V (Rojo):
  ├─► L298N +12V (con batería)
  ├─► HC-SR04 VCC
  └─► Resistencias 10kΩ (para LDRs)

LÍNEA GND (Negro):
  ├─► Arduino GND
  ├─► L298N GND
  ├─► HC-SR04 GND
  ├─► Batería -
  └─► Resistencias 10kΩ

LÍNEA DATOS (Verdes):
  ├─► Pin 2: L298N IN1 (Motor Izq Dirección)
  ├─► Pin 3: L298N IN2 (Motor Izq PWM)
  ├─► Pin 4: L298N IN3 (Motor Der Dirección)
  ├─► Pin 5: L298N IN4 (Motor Der PWM)
  ├─► Pin 7: HC-SR04 TRIG
  ├─► Pin 8: HC-SR04 ECHO
  ├─► A0: LDR Izquierda
  └─► A1: LDR Derecha
```

## Tabla de Control de Motores

Para el módulo L298N:
- IN1=HIGH, IN2=LOW  ► Motor avanza
- IN1=LOW, IN2=HIGH  ► Motor retrocede
- IN1=LOW, IN2=LOW   ► Motor parado
- IN1=HIGH, IN2=HIGH ► Motor parado (frenado)

El valor PWM (0-255) controla la velocidad.

## Cableado de Prueba Inicial

**Paso 1:** Conectar solo el Arduino y la batería
**Paso 2:** Conectar L298N sin motores
**Paso 3:** Conectar sensor ultrasónico
**Paso 4:** Conectar sensores LDR
**Paso 5:** Conectar motores (último)

## Precauciones

⚠️ **IMPORTANTE:**
- El GND del Arduino DEBE estar en común con el GND de la batería
- No conectar motor directamente a Arduino (demasiada corriente)
- Usar el driver L298N para proteger Arduino
- Verificar polaridad de batería
- Si nada funciona: revisar conexiones GND primero
- Los pines PWM son: 3, 5, 6, 9, 10, 11 en Arduino UNO
