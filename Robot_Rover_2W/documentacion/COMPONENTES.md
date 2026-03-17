# Lista de Componentes - Robot Rover 2W

## Componentes Principales

| Componente | Cantidad | Especificación | Precio Aprox. |
|-----------|----------|-----------------|-------------|
| Arduino UNO | 1 | Microcontrolador ATmega328P | $8-15 USD |
| Módulo Driver L298N | 1 | Controlador 2 motores DC | $3-5 USD |
| Motor DC | 2 | 3-6V, torque medio | $2-4 USD c/u |
| Ruedas | 2 | Compatible con motor | $2-3 USD c/u |
| Sensor HC-SR04 | 1 | Ultrasónico 2-400cm | $3-5 USD |
| Sensor LDR | 2 | 5mm fotoresistor | $0.5-1 USD c/u |
| Resistencia | 2 | 10kΩ (para LDR) | $0.1 USD c/u |
| Batería | 1 | 6V (4xAA) o 9V | $3-5 USD |
| Jumpers | 30+ | Macho-Macho/Hembra | $2-3 USD |
| Breadboard | 1 | 830 puntos | $3-5 USD |
| Cable USB | 1 | Para programar Arduino | $2-3 USD |
| **TOTAL ESTIMADO** | - | - | **$35-60 USD** |

## Descripción de Componentes

### 1. Arduino UNO
- Microcontrolador de 8 bits
- 13 pines digitales (2 para PWM de velocidad)
- 6 entradas analógicas (para sensores)
- Voltaje de operación: 5V

### 2. Módulo L298N
- Controlador de motor tipo puente H
- Voltaje de entrada: 5-35V
- Corriente máxima por canal: 2A
- Permite controlar 2 motores DC independientemente
- Tiene regulador 5V para alimentar Arduino

### 3. Motores DC
- Voltaje nominal: 3-6V
- RPM: 100-200 (velocidad media)
- Torque suficiente para mover rover
- Incluyen eje de 3-4mm para ruedas

### 4. Sensor HC-SR04
- Tipo: Ultrasónico
- Rango de medición: 2cm - 4 metros
- Precisión: ±3cm
- Voltaje: 5V
- Pines: VCC, GND, TRIG, ECHO

### 5. Sensor LDR (Fotoresistor)
- Rango de resistencia: 1kΩ (luz) - 10MΩ (oscuridad)
- Se usa con resistencia pull-down de 10kΩ
- Para detector de línea negra

### 6. Resistencias 10kΩ
- Para divisor de tensión con LDR
- Necesarias 2 unidades

### 7. Batería
- Opción A: 4 pilas AA en serie = 6V (recomendado)
- Opción B: Batería 9V (9V, menos duración)
- Capacidad: Mínimo 2000mAh para autonomía

## Herramientas Necesarias

- Soldador y soldadura (opcional, se puede usar protoboard)
- Multímetro
- Taladro pequeño (para montar chassis)
- Pegamento/epoxi para fijar componentes
- Cinta aislante

## Chasis/Estructura

- Puede ser:
  - Acrílico cortado a laser
  - Cartón grueso
  - Impresión 3D
  - Madera pequeña
- Dimensiones aproximadas: 10cm x 8cm x 5cm

## Kit Alternativo Recomendado
Si prefieres algo más rápido, existen kits educativos que incluyen casi todo:
- Robot Rover Kit Arduino 2WD (~$25-40 USD)
- SmartCar Arduino Kit (~$35-50 USD)
