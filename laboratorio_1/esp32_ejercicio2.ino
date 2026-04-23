S// --- SECCIÓN 1: Variables Globales ---
volatile unsigned long lastTime = 0;
volatile unsigned long currentTime = 0;
volatile unsigned long interval = 0;
volatile bool newData = false;

// En el DevKitC, busca el pin marcado como D2 o 2
const int buttonPin = 2; 

// --- SECCIÓN 2: Función de Interrupción (ISR) ---
// IRAM_ATTR asegura que la función corra desde la RAM para mayor velocidad
void IRAM_ATTR handleInterrupt() {
  currentTime = micros();            
  interval = currentTime - lastTime; 
  lastTime = currentTime;            
  newData = true;                    
}

// --- SECCIÓN 3: Configuración (Setup) ---
void setup() {
  Serial.begin(115200);
  
  // Usamos PULLDOWN interno para que el pin no flote
  pinMode(buttonPin, INPUT_PULLDOWN);
  
  // La interrupción se dispara cuando el voltaje sube (RISING) al presionar el botón
  attachInterrupt(digitalPinToInterrupt(buttonPin), handleInterrupt, RISING);
  
  Serial.println("--- Frecuencímetro con ESP32 Listo ---");
  Serial.println("Presiona el botón en D2 para medir...");
}

// --- SECCIÓN 4: Bucle Principal (Loop) ---
void loop() {
  if (newData) {
    // Protegemos la lectura de variables volátiles
    noInterrupts();
    unsigned long localInterval = interval;
    newData = false; 
    interrupts();

    // --- CÁLCULO DE FRECUENCIA ---
    // Si el intervalo es 0 (primera pulsación), evitamos división por cero
    if (localInterval > 0) {
      float freq = 1000000.0 / localInterval;

      // Mostramos resultados
      Serial.print("Intervalo: ");
      Serial.print(localInterval);
      Serial.print(" us | Frecuencia estimada: ");
      Serial.print(freq);
      Serial.println(" Hz");
    }
  }
}