# 🤖 Robot Rover 2 Ruedas con Arduino

Proyecto educativo de un rover de dos ruedas (2W) controlado por Arduino UNO con capacidad de:
- Control remoto básico (adelante, atrás, giros)
- Evasión de obstáculos (sensor ultrasónico)
- Seguimiento de línea (sensores LDR)

## 📋 Contenido del Proyecto

```
Robot_Rover_2W/
├── codigo/
│   └── Robot_Rover_Main.ino          # Código Arduino principal
├── esquemas/
│   └── conexiones.png                # Diagrama de conexiones (próximamente)
└── documentacion/
    ├── README.md                     # Este archivo
    ├── COMPONENTES.md                # Lista de materiales
    └── ESQUEMA_CONEXIONES.md         # Detalles de conexiones
```

## 🛠️ Componentes Necesarios

### Electrónica
- Arduino UNO
- Módulo Driver L298N (controlador de motores)
- 2 Motores DC 3-6V
- Sensor ultrasónico HC-SR04
- 2 Fotoresistores (LDR) 5mm
- 2 Resistencias 10kΩ
- Batería 6V (4x AA) o 9V

### Estructura
- 2 Ruedas compatibles con motores
- Chasís (cartón, acrílico o 3D)
- Rueda castor (pivote)
- Cables y jumpers
- Breadboard 830 puntos

**Costo aproximado:** $35-60 USD

Ver `COMPONENTES.md` para detalles completos.

## 📖 Instrucciones de Ensamblaje

### 1. Preparar el Chasís
- Cortar o usar chasís preecho
- Fijar motores en lados opuestos
- Agregar rueda castor al frente o atrás

### 2. Cableado Principal
- Conectar Arduino, L298N y batería de acuerdo a `ESQUEMA_CONEXIONES.md`
- Verificar que GND esté en común entre todos los componentes
- **Importante:** No conectar motores hasta verificar conexiones

### 3. Conectar Sensores
- Sensor HC-SR04 en el frente del rover
- Sensores LDR bajo el rover para detectar línea negra

### 4. Programación
- Conectar Arduino por USB a tu PC
- Abrir Arduino IDE
- Cargar el archivo `Robot_Rover_Main.ino`
- Seleccionar puerto COM y Arduino UNO
- Subir el código

### 5. Pruebas Iniciales
```
Prueba 1: Sin batería, solo USB
- Verificar que no hay cortocircuitos
- Usar multímetro si es necesario

Prueba 2: Conectar batería
- Los LEDs del Arduino deberían encenderse
- Usar Monitor Serial para ver mensajes

Prueba 3: Comandos básicos
- Abrir Monitor Serial (9600 baud)
- Enviar: 'A' para avanzar
- Enviar: 'P' para parar
```

## 🎮 Comandos del Robot

Enviar estos caracteres por Monitor Serial (9600 baud):

| Comando | Acción |
|---------|--------|
| **A** | Avanzar adelante |
| **R** | Retroceder atrás |
| **I** | Girar a la izquierda |
| **D** | Girar a la derecha |
| **E** | Modo evasión de obstáculos (automático) |
| **L** | Modo seguidor de línea (automático) |
| **P** | Parar completamente |

**Ejemplo de uso:**
```
A      (enviar) → Robot avanza
P      (enviar) → Robot para
E      (enviar) → Activa sensor ultrasónico, evita obstáculos automáticamente
```

## ⚙️ Parámetros Configurables

En el código Arduino puedes ajustar:

```cpp
velocidadBase = 200;       // 0-255, velocidad de movimiento adelante/atrás
velocidadGiro = 150;       // 0-255, velocidad al girar
distanciaMinima = 20;      // cm, distancia mínima antes de evadir
umbral = 500;              // 0-1023, sensibilidad del seguidor de línea
```

### Cómo Calibrar

**Para evasión de obstáculos:**
1. Modo E activado
2. Si evade muy tarde: reducir `distanciaMinima`
3. Si evade muy pronto: aumentar `distanciaMinima`

**Para seguidor de línea:**
1. Modo L activado
2. Colocar robot sobre línea negra en blanco
3. Ver valores en Monitor Serial
4. Ajustar `umbral` al promedio entre valores en línea y fuera de línea

## 🔧 Solución de Problemas

### El robot no se mueve
- Verificar conexiones del L298N
- Probar batería con multímetro (debe tener voltaje)
- Verificar que GND esté conectado

### El robot gira hacia un lado
- Ajustar velocidad de cada motor (PWM)
- Verificar que las ruedas giren sin fricción
- Alinear motores en paralelo

### Sensor ultrasónico no funciona
- Verificar pines TRIG (7) y ECHO (8)
- Probar con Monitor Serial (ver distancia)
- Si marca "0", revisar conexión ECHO

### Seguidor de línea no sigue línea
- Verificar sensores LDR reciben luz
- Calibrar `umbral` en el código
- Línea debe ser negro sobre fondo blanco
- Aumentar brillo del ambiente

### Arduino no carga código
- Verificar puerto COM en Administrador de dispositivos
- Seleccionar placa correcta (Arduino UNO)
- Reinstalar drivers CH340 si es necesario

## 📚 Recursos Adicionales

### Documentación
- Arduino: https://www.arduino.cc/reference/
- HC-SR04: Datasheet ultrasónico
- L298N: Manual del driver motor

### YouTube
- Buscar: "Arduino Robot Rover" - verás ejemplos visuales
- Buscar: "Arduino HC-SR04 Tutorial" - para sensor ultrasónico
- Buscar: "Arduino Line Follower" - para seguidor de línea

### Mejoras Futuras
- [ ] Agregar Bluetooth para control remoto
- [ ] Agregar LCD para mostrar información
- [ ] Sensor de velocidad (encoder)
- [ ] Batería recargable con cargador
- [ ] Aplicación móvil para control
- [ ] Agregar más sensores (temperatura, etc.)

## 📝 Notas Importantes

1. **Seguridad Electrical:** 
   - No tocar componentes con la mano mientras está alimentado
   - Batería nunca debe conectarse al revés
   - Los motores pueden calentarse en uso prolongado

2. **Mantenimiento:**
   - Limpiar sensores regularmente
   - Verificar conexiones sueltas
   - Reemplazar baterías cuando presente baja potencia

3. **Debugging:**
   - Siempre usar Monitor Serial para diagnosticar
   - Probar cada componente por separado
   - Comentar líneas de código para aislar problemas

## 👨‍💻 Autor

Proyecto educativo para práctica profesionalizante 2026

## 📄 Licencia

Libre para uso educativo y personal.

---

**¿Preguntas? Revisa primero la sección Solución de Problemas o consulta `ESQUEMA_CONEXIONES.md`**
