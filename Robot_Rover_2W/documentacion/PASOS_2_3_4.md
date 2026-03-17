# 🔧 Pasos 2, 3 y 4 - Ensamblaje, Programación y Calibración

---

## 📍 PASO 2: ARMAR EL ROBOT (Física)

### 2.1 - Preparar el Chasís

**Opción A: Chasís Prefabricado (Recomendado para principiantes)**
- Comprar kit rover 2WD pre-cortado (~$10-15)
- Ya tiene agujeros para motores y ruedas
- Solo necesitas montar componentes

**Opción B: Chasís DIY (Cartón)**
1. Tomar cartón grueso (caja de zapatos)
2. Cortar rectángulo 12 x 8 cm
3. Hacer 2 agujeros laterales para motores
4. Pegar motores con epóxi o pegamento fuerte

**Opción C: Chasís 3D**
- Buscar en Thingiverse: "Arduino 2WD Robot"
- Imprimir en impresora 3D local
- Más profesional pero requiere más tiempo

### 2.2 - Montar Motores

```
VISTA SUPERIOR DEL ROVER

        ┌─────────────────┐
        │    ARDUINO      │ ← (arriba)
        │  + Sensores     │
        │                 │
    ┌───┴────────────────┴───┐
    │  Motor  │      │ Motor  │
    │  Izq    │      │ Der    │
    ├─────────┼──────┼────────┤ ← Chasís
    │ ⚙ Rueda │      │ Rueda ⚙│
    │         │      │        │
    └─────────┼──────┼────────┘
              │      │
              └──────┘
           Rueda Castor
            (pivote)
```

**Pasos:**
1. Fijar motor izquierdo lado izquierdo con pernos/epóxi
2. Fijar motor derecho lado derecho
3. Verificar que eje de motores sale hacia afuera
4. Montar ruedas en ejes (fijar bien)
5. Agregar rueda castor atrás o adelante

### 2.3 - Verificar Mecánica

**Prueba Manual (sin electricidad):**
1. Girar rueda izquierda manualmente → debe girar libre
2. Girar rueda derecha manualmente → debe girar libre
3. Ambas deben girar con similar resistencia
4. Si una gira duro → revisar alineación

### 2.4 - Montar Breadboard y Arduino

1. Colocar Arduino UNO en breadboard (o fijar con velcro)
2. Fijar breadboard en chasís con velcro industrial
3. Dejar acceso a puerto USB para programación
4. Cables deben quedar organizados

### 2.5 - Montar Sensores

**Sensor Ultrasónico (HC-SR04):**
- Fijar en FRENTE del rover
- Puntas del sensor hacia adelante
- Usar soporte impreso o pegamento

**Sensores LDR:**
- Fijar en INFERIOR del rover (miren hacia el piso)
- Separados ~3 cm uno del otro
- Apuntar perpendicular al piso

---

## 💻 PASO 3: CARGAR CÓDIGO EN ARDUINO

### 3.1 - Instalar Arduino IDE

**En Windows:**
1. Ir a https://www.arduino.cc/en/software
2. Descargar "Windows Installer"
3. Ejecutar instalador (siguiente, siguiente...)
4. Reiniciar computadora

### 3.2 - Instalar Driver CH340 (si es necesario)

Si Arduino no aparece en puerto COM:

1. Descargar driver: https://sparks.gogo.co.nz/
2. Buscar "CH340" 
3. Descargar versión para Windows
4. Ejecutar archivo .exe
5. Reiniciar computadora

### 3.3 - Conectar Arduino

**Pasos:**
1. Conectar cable USB a Arduino UNO
2. Conectar otro extremo a PC
3. LED rojo Arduino debe prenderse
4. Esperar 2-3 segundos (reconocimiento)

### 3.4 - Abierto Arduino IDE

1. Ir a menú: **Herramientas > Puerto**
2. Seleccionar puerto COM (ej: COM3, COM4)
3. Ir a **Herramientas > Placa**
4. Seleccionar **Arduino UNO**

### 3.5 - Cargar Código

**OPCIÓN A: Copiar-Pegar**

1. Abrir archivo: `Robot_Rover_Main.ino`
2. Seleccionar TODO (Ctrl+A)
3. Copiar (Ctrl+C)
4. Abrir Arduino IDE
5. Pegar (Ctrl+V) en área principal
6. Hacer clic en botón ✓ (Verificar)

**OPCIÓN B: Abrir Directamente**

1. Arduino IDE → Archivo → Abrir
2. Navegar a: `Robot_Rover_2W/codigo/Robot_Rover_Main.ino`
3. Hacer clic en ✓ (Verificar)

### 3.6 - Verificar Código

Si ves:
```
Verificación completada
```
✅ Código está bien

Si ves errores en rojo:
- Revisar que copiaste TODO el código
- Verificar que no hay caracteres especiales dañados
- Volver a copiar desde archivo original

### 3.7 - Subir Código a Arduino

1. Hacer clic en flecha → (Subir)
2. Esperar mensaje: "Subida completada"
3. Arduino debe reiniciarse automáticamente

**Si falla la subida:**
- Verificar que Arduino está conectado por USB
- Verificar que seleccionaste puerto correcto (COM)
- Verificar que seleccionaste placa "Arduino UNO"
- Desconectar/reconectar USB

### 3.8 - Verificar que Cargó

1. Hacer clic en: **Herramientas > Monitor Serial**
2. En la esquina inferior, ver baudrate: **9600**
3. Esperar 2-3 segundos
4. Deberías ver mensaje:
   ```
   Robot Rover 2W - Iniciado
   Comandos: A=Avanzar, R=Retroceder, I=Girar Izq, D=Girar Der, E=Evadir, L=Seguir Linea, P=Parar
   ```

✅ ¡Código cargado exitosamente!

---

## ⚙️ PASO 4: CALIBRACIÓN

### 4.1 - PRUEBA 1: Verificación sin Batería

**Objetivo:** Asegurar no hay cortocircuitos

**Pasos:**
1. Arduino conectado solo por USB (SIN BATERÍA)
2. Monitor Serial abierto (9600 baud)
3. Ver mensajes sin problemas
4. Enviar comando 'P' (parar)
5. ✅ Si funciona → pasar a prueba 2

### 4.2 - PRUEBA 2: Conectar Batería

**IMPORTANTE - Orden de conexión:**
1. Desconectar USB de Arduino
2. Verificar batería NO está conectada a L298N
3. Usar multímetro para verificar polaridad batería (+ y -)
4. Conectar batería a L298N (primero positivo, luego negativo)
5. Reconectar USB a Arduino
6. Arduino debe encender con luz roja

**Si Arduino no prende:**
- Apagar batería inmediatamente
- Verificar polaridad (multímetro)
- Revisar conexión GND entre Arduino y L298N

### 4.3 - PRUEBA 3: Movimiento Básico

**PRIMERO: Sin motores físicos conectados**

1. Batería encendida
2. Monitor Serial abierto
3. Enviar comando 'A' (avanzar)
4. Escuchar: ¿Suena como si tractara de girar?
5. Si no se escucha nada:
   - Revisar pines L298N
   - Revisar conexiones PWM (pines 5, 6, 9)

**DESPUÉS: Conectar motores**

1. Apagar batería
2. Conectar motor izquierdo a OUT1, OUT2 de L298N
3. Conectar motor derecho a OUT3, OUT4 de L298N
4. Encender batería
5. Enviar comando 'A'
6. Motores deben girar → ruedas se mueven adelante

### 4.4 - CALIBRACIÓN: Velocidad de Motores

**Problema:** Robot gira hacia un lado en lugar de ir recto

**Diagnóstico:**
- Envía 'A' y observa hacia dónde tuerce
- Tuerce a LA IZQUIERDA = Motor derecho más rápido
- Tuerce A LA DERECHA = Motor izquierdo más rápido

**Solución - Editar código Arduino:**

1. Abrir `Robot_Rover_Main.ino` 
2. Buscar función `avanzar()` (línea ~130)
3. Si tuerce a izquierda, cambiar:

```cpp
// ANTES:
void avanzar(int velocidad) {
  digitalWrite(MOTOR_IZQ_A, HIGH);
  digitalWrite(MOTOR_IZQ_B, LOW);
  analogWrite(PWM_IZQ, velocidad);
  
  digitalWrite(MOTOR_DER_A, HIGH);
  digitalWrite(MOTOR_DER_B, LOW);
  analogWrite(PWM_DER, velocidad);
}

// DESPUÉS (si tuerce a izquierda):
void avanzar(int velocidad) {
  digitalWrite(MOTOR_IZQ_A, HIGH);
  digitalWrite(MOTOR_IZQ_B, LOW);
  analogWrite(PWM_IZQ, velocidad);
  
  digitalWrite(MOTOR_DER_A, HIGH);
  digitalWrite(MOTOR_DER_B, LOW);
  analogWrite(PWM_DER, velocidad - 15);  // ← Reducir derecha
}
```

4. Ajustar valor (15, 20, 25, etc) hasta ir recto
5. Subir código nuevamente
6. Probar 'A' → debe ir recto ✅

### 4.5 - CALIBRACIÓN: Sensor Ultrasónico

**Prueba 1: ¿Funciona?**
1. Enviar comando 'E' (evasión)
2. Ver Monitor Serial → debe mostrar distancias:
   ```
   Distancia: 45 cm
   Distancia: 42 cm
   Distancia: 38 cm
   ```

**Si NO ve distancias:**
- Revisar pines 7 (TRIGGER) y 8 (ECHO)
- Verificar conexiones del sensor
- Revisar que no hay cortocircuitos

**Ajustar sensibilidad:**

En código, línea ~180, variable:
```cpp
int distanciaMinima = 20;  // Ajustar este valor
```

- MENOR valor (15) = Evade más lejos
- MAYOR valor (30) = Evade más cerca

### 4.6 - CALIBRACIÓN: Seguidor de Línea

**Preparar:**
1. Dibujar línea negra (marcador grueso o cinta negra) sobre piso blanco
2. Línea debe tener ~2 cm de ancho
3. Robot debe estar sobre esta línea

**Prueba 1: Leer sensores**
1. Monitor Serial abierto (9600)
2. Enviar comando 'L' (seguidor línea)
3. Colocar robot SOBRE línea negra
4. Ver Monitor → valores bajos (ej: 200-300)
5. Colocar robot FUERA línea (fondo blanco)
6. Ver Monitor → valores altos (ej: 700-900)

**Si no ve cambios:**
- Revisar sensores LDR conectados a A0 y A1
- Aumentar/disminuir iluminación ambiente
- Línea DEBE ser muy negra

**Encontrar umbral correcto:**

Fórmula:
```
Umbral = (Valor_sobre_línea + Valor_fuera_línea) / 2
```

Ejemplo:
- Sobre línea: 250
- Fuera línea: 750
- Umbral = (250 + 750) / 2 = 500 ✓

En código, línea ~220:
```cpp
int umbral = 500;  // Cambiar según TUS valores
```

**Prueba 2: Seguir línea**
1. Colocar robot en línea negra
2. Enviar 'L'
3. Robot debe:
   - Avanzar cuando ambos sensores en línea
   - Girar izquierda quando solo derecha en línea
   - Girar derecha cuando solo izquierda en línea
   - Parar cuando pierde línea
4. Si no funciona → revisar umbral

---

## ✅ CHECKLIST FINAL

### Antes de Empezar
- [ ] Arduino IDE instalado
- [ ] Driver CH340 instalado (si necesario)
- [ ] Componentes mecánicos armados
- [ ] Sensores montados en posición correcta

### Paso 3 Completado
- [ ] Arduino conectado por USB
- [ ] Puerto COM seleccionado correctamente
- [ ] Placa "Arduino UNO" seleccionada  
- [ ] Código cargado sin errores
- [ ] Monitor Serial muestra mensaje inicial

### Paso 4 Completado
- [ ] Prueba 1: Sin batería funciona
- [ ] Prueba 2: Con batería enciende
- [ ] Prueba 3: Motores giran
- [ ] Calibración: Robot va recto
- [ ] Sensor ultrasónico: Muestra distancias
- [ ] Sensores LDR: Detectan línea

---

## 🆘 Problemas Comunes

| Problema | Causa | Solución |
|----------|-------|----------|
| Arduino no aparece en puerto COM | Driver no instalado | Ver sección 3.2 |
| Código no sube | Puerto COM incorrecto | Verificar puerto en Herramientas |
| Monitor Serial sin mensajes | Baudrate incorrecto | Cambiar a 9600 |
| Motores no giran | Conexión L298N incorrecta | Revisar pines 2,3,4,5,6,9 |
| Solo una rueda gira | Motor desconectado | Verificar OUT1-OUT4 |
| Sensor ultrasónico no funciona | Pines 7,8 incorrectos | Revisar conexión TRIG/ECHO |
| Seguidor no detecta línea | Umbral incorrecto | Recalibrar según valores reales |

---

## 🎓 Ejercicios de Práctica

Una vez calibrado todo:

**Ejercicio 1: Línea Recta**
- Comando: A
- Objetivo: Avanzar 2 metros recto
- ✅ Éxito: Va recto sin desviarse

**Ejercicio 2: Cuadrado**
- Comandos: A 1seg, I 0.5seg, repetir 4 veces
- Objetivo: Hacer cuadrado
- ✅ Éxito: Vuelve al punto de partida

**Ejercicio 3: Evade Automático**
- Comando: E
- Objetivo: Evade 5 obstáculos seguidos
- ✅ Éxito: No choca nunca

**Ejercicio 4: Seguidor de Línea**
- Comando: L
- Objetivo: Seguir línea sin salirse
- ✅ Éxito: Completa circuito sin errores

---

**¿Atascado? Revisa la sección 🆘 Problemas Comunes o retrocede un paso.**
