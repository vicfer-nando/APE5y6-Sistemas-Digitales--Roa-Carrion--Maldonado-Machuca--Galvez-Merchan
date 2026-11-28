
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Pines del ESP32
const int PIN_LM35 = 34;
const int PIN_LED = 19;
const int SDA_PIN = 21;
const int SCL_PIN = 22;

// Configuracion de la pantalla LCD
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Configuracion del filtro
const int N = 10;
float buffer[N] = {0};
float suma = 0;
int indice = 0;
int muestras = 0;

// Intervalos de tiempo
const unsigned long TS = 100;
const unsigned long TLCD = 500;

unsigned long tiempoMuestra = 0;
unsigned long tiempoLCD = 0;

// Umbrales de la alarma
const float T_ON = 28.0;
const float T_OFF = 26.0;

bool alarma = false;

float temperaturaCruda = 0;
float temperaturaFiltrada = 0;

// Caracter personalizado de grados
byte simboloGrado[8] = {
  0b00110,
  0b01001,
  0b01001,
  0b00110,
  0b00000,
  0b00000,
  0b00000,
  0b00000
};

void setup() {
  Serial.begin(115200);

  // Configuracion del ADC
  analogSetAttenuation(ADC_0db);

  // Configuracion del LED
  pinMode(PIN_LED, OUTPUT);
  digitalWrite(PIN_LED, LOW);

  // Inicializacion del bus I2C
  Wire.begin(SDA_PIN, SCL_PIN);

  // Inicializacion de la LCD
  lcd.init();
  lcd.backlight();
  lcd.createChar(0, simboloGrado);

  lcd.setCursor(0, 0);
  lcd.print("Iniciando...");
  lcd.setCursor(0, 1);
  lcd.print("Alarma: NO");
}

void loop() {
  unsigned long ahora = millis();

  // Lectura cada 100 ms
  if (ahora - tiempoMuestra >= TS) {
    tiempoMuestra = ahora;

    // Leer el LM35 en milivoltios
    int milivoltios = analogReadMilliVolts(PIN_LM35);

    // Conversion a grados Celsius
    temperaturaCruda = milivoltios / 10.0;

    // Media movil con buffer circular
    suma -= buffer[indice];
    buffer[indice] = temperaturaCruda;
    suma += buffer[indice];

    indice = (indice + 1) % N;

    if (muestras < N) {
      muestras++;
    }

    temperaturaFiltrada = suma / muestras;

    // Control de alarma con histeresis
    if (!alarma && temperaturaFiltrada >= T_ON) {
      alarma = true;
    }
    else if (alarma && temperaturaFiltrada <= T_OFF) {
      alarma = false;
    }

    // Encender o apagar el LED
    digitalWrite(PIN_LED, alarma ? HIGH : LOW);

    // Enviar datos al puerto serie
    Serial.print("T_cruda:");
    Serial.print(temperaturaCruda, 2);
    Serial.print(",T_filtrada:");
    Serial.println(temperaturaFiltrada, 2);
  }

  // Actualizar la pantalla cada 500 ms
  if (ahora - tiempoLCD >= TLCD && muestras > 0) {
    tiempoLCD = ahora;

    // Primera fila: temperatura
    char texto[17];

    snprintf(texto, sizeof(texto),
             "Temp: %5.1f", temperaturaFiltrada);

    lcd.setCursor(0, 0);
    lcd.print(texto);
    lcd.write((uint8_t)0);
    lcd.print("C   ");

    // Segunda fila: estado de la alarma
    lcd.setCursor(0, 1);

    if (alarma) {
      lcd.print("Alarma: SI      ");
    } else {
      lcd.print("Alarma: NO      ");
    }
  }
}
