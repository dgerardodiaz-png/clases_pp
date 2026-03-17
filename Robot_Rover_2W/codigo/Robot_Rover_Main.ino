/*
 * ROBOT ROVER 2 RUEDAS CON ARDUINO UNO
 * Control de motores + Sensor distancia + Sensor luz (seguidor de línea)
 * 
 * Componentes:
 * - Arduino UNO
 * - Módulo driver L298N (2 motores DC)
 * - 2 motores DC
 * - Sensor HC-SR04 (ultrasónico para distancia)
 * - Sensor LDR (luz para seguidor de línea)
 * - 2 ruedas
 * - Batería 6-12V
 * - Jumpers y breadboard
 */

// ===== PINES MOTOR IZQUIERDO =====
#define MOTOR_IZQ_A 2      // Control dirección motor izq
#define MOTOR_IZQ_B 3      // PWM velocidad motor izq
#define PWM_IZQ 5          // Pin PWM para velocidad

// ===== PINES MOTOR DERECHO =====
#define MOTOR_DER_A 4      // Control dirección motor der
#define MOTOR_DER_B 9      // PWM velocidad motor der
#define PWM_DER 6          // Pin PWM para velocidad

// ===== PINES SENSOR ULTRASÓNICO HC-SR04 =====
#define TRIGGER_PIN 7      // Pin Trigger
#define ECHO_PIN 8         // Pin Echo

// ===== PINES SENSORES LDR (SEGUIDOR DE LÍNEA) =====
#define LDR_IZQUIERDA A0   // Sensor LDR izquierdo
#define LDR_DERECHA A1     // Sensor LDR derecho

// ===== VARIABLES DE MOVIMIENTO =====
int velocidadBase = 200;   // Velocidad base (0-255)
int velocidadGiro = 150;   // Velocidad al girar
int distanciaMinima = 20;  // cm - distancia para evitar obstáculos

// ===== MODOS DE OPERACIÓN =====
enum Modo { PARADO, AVANZAR, RETROCEDER, GIRAR_IZQ, GIRAR_DER, EVADIR_OBSTACULOS, SEGUIR_LINEA };
Modo modoActual = PARADO;

void setup() {
  Serial.begin(9600);
  
  // Configurar pines motores como salida
  pinMode(MOTOR_IZQ_A, OUTPUT);
  pinMode(MOTOR_IZQ_B, OUTPUT);
  pinMode(PWM_IZQ, OUTPUT);
  
  pinMode(MOTOR_DER_A, OUTPUT);
  pinMode(MOTOR_DER_B, OUTPUT);
  pinMode(PWM_DER, OUTPUT);
  
  // Configurar sensor ultrasónico
  pinMode(TRIGGER_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  
  // Configurar sensores LDR como entrada
  pinMode(LDR_IZQUIERDA, INPUT);
  pinMode(LDR_DERECHA, INPUT);
  
  Serial.println("Robot Rover 2W - Iniciado");
  Serial.println("Comandos: A=Avanzar, R=Retroceder, I=Girar Izq, D=Girar Der, E=Evadir, L=Seguir Linea, P=Parar");
}

void loop() {
  // Leer comandos del Monitor Serial
  if (Serial.available() > 0) {
    char comando = Serial.read();
    
    switch(comando) {
      case 'A':
        modoActual = AVANZAR;
        Serial.println("Avanzando...");
        break;
      case 'R':
        modoActual = RETROCEDER;
        Serial.println("Retrocediendo...");
        break;
      case 'I':
        modoActual = GIRAR_IZQ;
        Serial.println("Girando a la izquierda...");
        break;
      case 'D':
        modoActual = GIRAR_DER;
        Serial.println("Girando a la derecha...");
        break;
      case 'E':
        modoActual = EVADIR_OBSTACULOS;
        Serial.println("Modo evasión de obstáculos activado");
        break;
      case 'L':
        modoActual = SEGUIR_LINEA;
        Serial.println("Modo seguidor de línea activado");
        break;
      case 'P':
        modoActual = PARADO;
        Serial.println("Parado");
        break;
    }
  }
  
  // Ejecutar modo actual
  switch(modoActual) {
    case AVANZAR:
      avanzar(velocidadBase);
      break;
    case RETROCEDER:
      retroceder(velocidadBase);
      break;
    case GIRAR_IZQ:
      girarIzquierda(velocidadGiro);
      delay(500); // Girar 0.5 segundos
      parar();
      modoActual = PARADO;
      break;
    case GIRAR_DER:
      girarDerecha(velocidadGiro);
      delay(500);
      parar();
      modoActual = PARADO;
      break;
    case EVADIR_OBSTACULOS:
      evadirObstaculos();
      break;
    case SEGUIR_LINEA:
      seguirLinea();
      break;
    case PARADO:
      parar();
      break;
  }
}

// ===== FUNCIONES DE MOVIMIENTO =====

void avanzar(int velocidad) {
  // Motor izquierdo adelante
  digitalWrite(MOTOR_IZQ_A, HIGH);
  digitalWrite(MOTOR_IZQ_B, LOW);
  analogWrite(PWM_IZQ, velocidad);
  
  // Motor derecho adelante
  digitalWrite(MOTOR_DER_A, HIGH);
  digitalWrite(MOTOR_DER_B, LOW);
  analogWrite(PWM_DER, velocidad);
}

void retroceder(int velocidad) {
  // Motor izquierdo atrás
  digitalWrite(MOTOR_IZQ_A, LOW);
  digitalWrite(MOTOR_IZQ_B, HIGH);
  analogWrite(PWM_IZQ, velocidad);
  
  // Motor derecho atrás
  digitalWrite(MOTOR_DER_A, LOW);
  digitalWrite(MOTOR_DER_B, HIGH);
  analogWrite(PWM_DER, velocidad);
}

void girarIzquierda(int velocidad) {
  // Motor izquierdo parado/lento
  digitalWrite(MOTOR_IZQ_A, LOW);
  digitalWrite(MOTOR_IZQ_B, LOW);
  analogWrite(PWM_IZQ, 0);
  
  // Motor derecho adelante
  digitalWrite(MOTOR_DER_A, HIGH);
  digitalWrite(MOTOR_DER_B, LOW);
  analogWrite(PWM_DER, velocidad);
}

void girarDerecha(int velocidad) {
  // Motor izquierdo adelante
  digitalWrite(MOTOR_IZQ_A, HIGH);
  digitalWrite(MOTOR_IZQ_B, LOW);
  analogWrite(PWM_IZQ, velocidad);
  
  // Motor derecho parado/lento
  digitalWrite(MOTOR_DER_A, LOW);
  digitalWrite(MOTOR_DER_B, LOW);
  analogWrite(PWM_DER, 0);
}

void parar() {
  digitalWrite(MOTOR_IZQ_A, LOW);
  digitalWrite(MOTOR_IZQ_B, LOW);
  analogWrite(PWM_IZQ, 0);
  
  digitalWrite(MOTOR_DER_A, LOW);
  digitalWrite(MOTOR_DER_B, LOW);
  analogWrite(PWM_DER, 0);
}

// ===== SENSOR ULTRASÓNICO =====

long medirDistancia() {
  // Enviar pulso de trigger
  digitalWrite(TRIGGER_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIGGER_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIGGER_PIN, LOW);
  
  // Medir tiempo de retorno
  long duracion = pulseIn(ECHO_PIN, HIGH, 23200);
  
  // Calcular distancia (duracion en microsegundos, resultado en cm)
  long distancia = duracion / 58;
  
  return distancia;
}

// ===== MODO EVASIÓN DE OBSTÁCULOS =====

void evadirObstaculos() {
  long distancia = medirDistancia();
  
  Serial.print("Distancia: ");
  Serial.print(distancia);
  Serial.println(" cm");
  
  if (distancia > distanciaMinima) {
    // Camino libre, avanzar
    avanzar(velocidadBase);
  } else {
    // Obstáculo detectado
    Serial.println("¡Obstáculo detectado! Evadiendo...");
    parar();
    delay(300);
    
    // Retroceder
    retroceder(velocidadBase - 50);
    delay(400);
    
    // Girar a la derecha
    girarDerecha(velocidadGiro);
    delay(600);
    
    parar();
    delay(300);
  }
}

// ===== MODO SEGUIDOR DE LÍNEA =====

void seguirLinea() {
  // Leer sensores LDR
  int luzIzq = analogRead(LDR_IZQUIERDA);
  int luzDer = analogRead(LDR_DERECHA);
  
  Serial.print("LDR Izq: ");
  Serial.print(luzIzq);
  Serial.print(" | LDR Der: ");
  Serial.println(luzDer);
  
  int umbral = 500;  // Ajustar según tu iluminación
  
  if (luzIzq < umbral && luzDer < umbral) {
    // Ambos sensores en línea negra - avanzar
    avanzar(velocidadBase);
  } 
  else if (luzIzq < umbral && luzDer > umbral) {
    // Línea a la izquierda - girar izquierda
    girarIzquierda(velocidadGiro);
    delay(100);
  } 
  else if (luzIzq > umbral && luzDer < umbral) {
    // Línea a la derecha - girar derecha
    girarDerecha(velocidadGiro);
    delay(100);
  } 
  else {
    // Línea perdida - parar
    parar();
  }
}
