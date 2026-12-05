// ============================================================================
// ECG PQRST de alta definición (ECG Click) + EMG (MyoWare v1.0 a 3.3V)
// Placa: Arduino Mega 2560 | Velocidad: 115200 baud | Muestreo: 250 Hz
// ============================================================================

// Cambia a 1 si quieres ocultar temporalmente el EMG en el Serial Plotter
// para hacer zoom exclusivo sobre las ondas P-Q-R-S-T del ECG.
#define SOLO_ECG 0

const uint8_t PIN_ECG     = A0; // MikroE ECG Click -> Pin AN  (5V)
const uint8_t PIN_EMG_RAW = A1; // MyoWare v1.0     -> Pin RAW (3.3V)
const uint8_t PIN_EMG_ENV = A2; // MyoWare v1.0     -> Pin SIG/ENV (3.3V)

const unsigned long INTERVALO_MUESTREO_US = 4000UL; // 250 Hz
unsigned long tiempoAnterior = 0;

// --- Etapa 1: Filtro Notch 60 Hz (fs = 250 Hz, Q = 25) ---
float nx1 = 0, nx2 = 0, ny1 = 0, ny2 = 0;
const float nb0 =  0.9804301f;
const float nb1 = -0.1231234f;
const float nb2 =  0.9804301f;
const float na1 = -0.1231234f;
const float na2 =  0.9608602f;

// --- Etapa 2: Rastreador de línea base (Pasa-altos ~0.5 Hz) ---
float lineaBaseECG = 0;

// --- Etapa 3: Filtro Pasabajos Butterworth 35 Hz (fs = 250 Hz) ---
float lx1 = 0, lx2 = 0, ly1 = 0, ly2 = 0;
const float lb0 =  0.1173510f;
const float lb1 =  0.2347021f;
const float lb2 =  0.1173510f;
const float la1 = -0.8252324f;
const float la2 =  0.2946365f;

// Factor de amplificación visual para observar claramente P, Q, R, S y T
const float GANANCIA_ECG = 3.0f;

int procesarECG(float entrada) {
  // 1. Eliminar interferencia de 60 Hz del cargador
  float sin60Hz = nb0 * entrada + nb1 * nx1 + nb2 * nx2 - na1 * ny1 - na2 * ny2;
  nx2 = nx1; nx1 = entrada;
  ny2 = ny1; ny1 = sin60Hz;

  // 2. Centrar señal eliminando deriva de línea base
  lineaBaseECG = 0.9875f * lineaBaseECG + 0.0125f * sin60Hz;
  float centrada = sin60Hz - lineaBaseECG;

  // 3. Suavizar ruido de alta frecuencia conservando el complejo QRS
  float suave = lb0 * centrada + lb1 * lx1 + lb2 * lx2 - la1 * ly1 - la2 * ly2;
  lx2 = lx1; lx1 = centrada;
  ly2 = ly1; ly1 = suave;

  // 4. Amplificar y ubicar la línea base isoeléctrica en 500
  int salidaPlotter = (int)(suave * GANANCIA_ECG + 500.0f);
  return constrain(salidaPlotter, 0, 1023);
}

void setup() {
  Serial.begin(115200);

  pinMode(PIN_ECG, INPUT);
  pinMode(PIN_EMG_RAW, INPUT);
  pinMode(PIN_EMG_ENV, INPUT);

  // Inicializar filtros con el valor en reposo para evitar saltos iniciales
  float inicial = (float)analogRead(PIN_ECG);
  nx1 = nx2 = ny1 = ny2 = inicial;
  lineaBaseECG = inicial;

  tiempoAnterior = micros();
}

void loop() {
  unsigned long tiempoActual = micros();

  if (tiempoActual - tiempoAnterior >= INTERVALO_MUESTREO_US) {
    tiempoAnterior = tiempoActual;

    analogRead(PIN_ECG);
    int valorECG = procesarECG((float)analogRead(PIN_ECG));

    analogRead(PIN_EMG_RAW);
    int valorEMGRaw = analogRead(PIN_EMG_RAW);

    analogRead(PIN_EMG_ENV);
    int valorEMGEnv = analogRead(PIN_EMG_ENV);

#if SOLO_ECG
    Serial.print("ECG_PQRST:");
    Serial.println(valorECG);
#else
    Serial.print("ECG_PQRST:");
    Serial.print(valorECG);
    Serial.print("\tEMG_RAW:");
    Serial.print(valorEMGRaw);
    Serial.print("\tEMG_ENV:");
    Serial.println(valorEMGEnv);
#endif
  }
}