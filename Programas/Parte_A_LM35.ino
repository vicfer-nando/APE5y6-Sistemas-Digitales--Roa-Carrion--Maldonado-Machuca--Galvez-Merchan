
const int PIN_LM35 = 34;
const int N = 10;
const unsigned long TS = 100;

float buffer[N] = {0};
float suma = 0;
int indice = 0;
int muestras = 0;

unsigned long tiempoAnterior = 0;

void setup() {
  Serial.begin(115200);
  analogSetAttenuation(ADC_0db);
}

void loop() {
  unsigned long tiempoActual = millis();

  if (tiempoActual - tiempoAnterior >= TS) {
    tiempoAnterior = tiempoActual;

    // Lectura del LM35 en milivoltios
    int milivoltios = analogReadMilliVolts(PIN_LM35);

    // Conversion a grados Celsius
    float temperaturaCruda = milivoltios / 10.0;

    // Filtro de media movil con buffer circular
    suma -= buffer[indice];
    buffer[indice] = temperaturaCruda;
    suma += buffer[indice];

    indice = (indice + 1) % N;

    if (muestras < N) {
      muestras++;
    }

    float temperaturaFiltrada = suma / muestras;

    // Datos para el Serial Plotter
    Serial.print("T_cruda:");
    Serial.print(temperaturaCruda, 2);
    Serial.print(",T_filtrada:");
    Serial.println(temperaturaFiltrada, 2);
  }
}
