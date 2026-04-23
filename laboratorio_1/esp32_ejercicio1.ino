S// Definición de pines
const int buttonPin = 4; 

volatile int pulseCount = 0;
volatile unsigned long lastInterruptTime = 0;
const unsigned long debounceDelay = 200; // Aumentamos un poco por el capacitor de 2.2uF

void IRAM_ATTR countPulse() {
  unsigned long interruptTime = millis();
  
  // 1. Antirrebote por tiempo
  if (interruptTime - lastInterruptTime > debounceDelay) {
    
    // 2. VALIDACIÓN EXTRA: 
    // Al entrar aquí, leemos el pin. Como es FALLING, solo debe contar si el pin está en LOW.
    // Si al soltar el botón hubo un ruido y el pin ya está en HIGH, lo ignoramos.
    if (digitalRead(buttonPin) == LOW) {
      pulseCount++;
    }
    
    lastInterruptTime = interruptTime;
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(buttonPin, INPUT_PULLUP); // Tu resistencia de 10k externa hace el Pull-up
  attachInterrupt(digitalPinToInterrupt(buttonPin), countPulse, FALLING);
  Serial.println("Sistema mejorado. Esperando pulsos...");
}

void loop() {
  static int lastReportedCount = 0;
  if (pulseCount != lastReportedCount) {
    Serial.print("Pulsos contados: ");
    Serial.println(pulseCount);
    lastReportedCount = pulseCount;
  }
}