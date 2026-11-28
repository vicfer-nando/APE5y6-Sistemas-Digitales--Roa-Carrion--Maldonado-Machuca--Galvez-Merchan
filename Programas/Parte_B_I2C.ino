
#include <Wire.h>

void setup() {
  Serial.begin(115200);

  // SDA = GPIO21, SCL = GPIO22
  Wire.begin(21, 22);

  Serial.println("Escaner I2C iniciado");
}

void loop() {
  byte error;
  int dispositivos = 0;

  Serial.println("Escaneando dispositivos I2C...");

  for (int direccion = 1; direccion <= 126; direccion++) {

    Wire.beginTransmission(direccion);
    error = Wire.endTransmission();

    if (error == 0) {
      Serial.print("Dispositivo encontrado en 0x");

      if (direccion < 16) {
        Serial.print("0");
      }

      Serial.println(direccion, HEX);
      dispositivos++;
    }
  }

  if (dispositivos == 0) {
    Serial.println("No se encontraron dispositivos I2C");
  } else {
    Serial.print("Total de dispositivos: ");
    Serial.println(dispositivos);
  }

  Serial.println("Escaneo finalizado");
  Serial.println();

  delay(5000);
}
