# 🎯 Guía de Calibración - Robot Rover 2W

## Calibración de Velocidad de Motores

### Problema
El robot gira hacia un lado cuando debería ir recto.

### Solución

**1. Identificar cuál motor es más lento**

Envía comando 'A' en Monitor Serial y observa hacia dónde tuerce.
- Tuerce hacia la IZQUIERDA = Motor derecho es más rápido
- Tuerce hacia la DERECHA = Motor izquierdo es más rápido

**2. Ajustar en el código**

En `Robot_Rover_Main.ino`, función `avanzar()`:

```cpp
// ANTES (velocidades iguales)
void avanzar(int velocidad) {
  digitalWrite(MOTOR_IZQ_A, HIGH);
  digitalWrite(MOTOR_IZQ_B, LOW);
  analogWrite(PWM_IZQ, velocidad);      // Mismo valor
  
  digitalWrite(MOTOR_DER_A, HIGH);
  digitalWrite(MOTOR_DER_B, LOW);
  analogWrite(PWM_DER, velocidad);      // Mismo valor
}

// DESPUÉS (velocidades ajustadas)
void avanzar(int velocidad) {
  digitalWrite(MOTOR_IZQ_A, HIGH);
  digitalWrite(MOTOR_IZQ_B, LOW);
  analogWrite(PWM_IZQ, velocidad - 10);  // Reducir si gira hacia derecha
  
  digitalWrite(MOTOR_DER_A, HIGH);
  digitalWrite(MOTOR_DER_B, LOW);
  analogWrite(PWM_DER, velocidad);
}
```

**3. Proceso de ajuste**

- Aumenta/disminuye uno de los valores en incrementos de 5-10
- Prueba el comando 'A' nuevamente
- Repite hasta que vaya recto

**Ejemplo:** Si tuerce a la izquierda:
```cpp
analogWrite(PWM_DER, velocidad - 15);  // Reduce motor derecho
```

---

## Calibración del Sensor Ultrasónico

### Prueba de Funcionamiento

Sube el código y abre Monitor Serial (9600 baud).

Envía comando 'E' para activar evasión de obstáculos.

Deberías ver:
```
Distancia: 45 cm
Distancia: 42 cm
Distancia: 38 cm
...
```

### Si no ves distancias

**Verificar pines:**
```cpp
#define TRIGGER_PIN 7
#define ECHO_PIN 8
```

**Verificar conexiones físicas:**
- HC-SR04 VCC → 5V Arduino
- HC-SR04 GND → GND Arduino
- HC-SR04 TRIG → Pin 7 Arduino
- HC-SR04 ECHO → Pin 8 Arduino

### Calibrar Distancia de Detección

La variable `distanciaMinima` controla cuándo evade.

**Si evade muy pronto:**
```cpp
distanciaMinima = 20;  // Cambiar a
distanciaMinima = 30;  // Detecta obstáculos más cerca
```

**Si evade muy tarde:**
```cpp
distanciaMinima = 30;  // Cambiar a
distanciaMinima = 15;  // Detecta obstáculos más lejos
```

---

## Calibración del Seguidor de Línea

### Requisitos

- Línea negra o muy oscura
- Fondo blanco o muy claro
- Iluminación consistente

### Prueba Inicial

1. Coloca el robot en línea negra
2. Abre Monitor Serial
3. Envía comando 'L'
4. Verás valores como:

```
LDR Izq: 250  | LDR Der: 280
LDR Izq: 245  | LDR Der: 275
...
```

Mueve robot fuera de línea:
```
LDR Izq: 800  | LDR Der: 750
LDR Izq: 820  | LDR Der: 780
...
```

### Encontrar el Umbral Correcto

El umbral es el valor límite para detectar línea.

**Fórmula:**
```
Umbral = (Valor_en_línea + Valor_fuera_línea) / 2
```

**Ejemplo:**
- Valor en línea: 300
- Valor fuera de línea: 800
- Umbral = (300 + 800) / 2 = 550

### Ajustar en el Código

```cpp
void seguirLinea() {
  int luzIzq = analogRead(LDR_IZQUIERDA);
  int luzDer = analogRead(LDR_DERECHA);
  
  int umbral = 500;  // ◄── CAMBIAR AQUÍ según tus valores
  
  if (luzIzq < umbral && luzDer < umbral) {
    avanzar(velocidadBase);
  }
  // ... resto del código
}
```

### Problemas de Seguimiento

**El robot no sigue la línea**
- Verificar que sensores estén a 2-3cm del suelo
- Línea debe ser muy negra/oscura
- Fondo debe ser muy blanco/claro
- Revisar `umbral`, puede estar mal configurado

**El robot oscila (zigzaguea)**
- `umbral` muy cercano a los valores sin línea
- Aumentar o disminuir `umbral` en +/-50

**El robot pierde la línea en curvas**
- Reducir `velocidadBase` en seguidor de línea
- Aumentar velocidad de reacción reduciendo delay()

### Test de Sensores LDR

Para verificar que los sensores leen bien:

Agregar este código temporalmente en `loop()`:

```cpp
void loop() {
  int izq = analogRead(LDR_IZQUIERDA);
  int der = analogRead(LDR_DERECHA);
  
  Serial.print("Izq: ");
  Serial.print(izq);
  Serial.print("\tDer: ");
  Serial.println(der);
  
  delay(200);
}
```

---

## Calibración Completa - Paso a Paso

### Día 1: Movimiento Básico
1. ✅ Verificar robot avanza recto con 'A'
2. ✅ Verificar robot retrocede recto con 'R'
3. ✅ Calibrar velocidades si es necesario

### Día 2: Evasión de Obstáculos
1. ✅ Verificar sensor ultrasónico funciona
2. ✅ Colocar obstáculo a diferentes distancias
3. ✅ Ajustar `distanciaMinima` según necesites

### Día 3: Seguidor de Línea
1. ✅ Marcar línea negra clara en piso blanco
2. ✅ Calibrar `umbral` según ambiente
3. ✅ Probar seguimiento en líneas rectas
4. ✅ Probar seguimiento en curvas

---

## Herramientas Útiles

### Monitor Serial
- Baud rate: **9600**
- Ver valores de sensores
- Enviar comandos al arduino

### Multímetro
- Verificar voltaje batería
- Verificar continuidad de cables
- Medir resistencia de LDR

### Luz Adicional
- Aumentar claridad para sensores
- Usar lámpara LED si ambiente oscuro

---

## Tabla de Referencia Rápida

| Parámetro | Rango | Por Defecto | Ajuste Si... |
|-----------|-------|-------------|------------|
| velocidadBase | 0-255 | 200 | Robot lento (↑) o rápido (↓) |
| velocidadGiro | 0-255 | 150 | Giro lento (↑) o rápido (↓) |
| distanciaMinima | 5-50 | 20 | Evade pronto (↑) o tarde (↓) |
| umbral LDR | 0-1023 | 500 | Línea no detecta (~bisecta valores) |

---

## Ejercicio: Robot Autónomo

Una vez calibrado, el robot puede:

1. **Navegar autonomía sin chocar**
   - Enviar 'E'
   - Robot evita obstáculos solo

2. **Seguir línea**
   - Enviar 'L'  
   - Robot sigue línea negra

3. **Combinación**: Modificar código para:
   - Primero evade obstáculos
   - Luego sigue línea Si ve línea
   - Interesante para laberintos

---

**¿Problemas? Vuelve a los pasos de verificación básica primero.**
