#include <Arduino.h>
#include <HardwareSerial.h>
#include "Laser.h"
#include "GNSS.h"
#include "BLEManager.h"

// ====== Objetos UART ======
HardwareSerial GNSS_Serial(2);
HardwareSerial Laser_Serial(1);

// Objeto para la comunicación BLE
BLEManager bleManager("GNSS_PRO_GRV");

// Objetos de los sensores
LaserSensor laser(Laser_Serial, bleManager);
GNSSModule gnss(GNSS_Serial, bleManager);


// ====== SETUP ======
void setup() {
  Serial.begin(115200);
  bleManager.begin();
  laser.begin(9600);
  gnss.begin(115200);
}

// ====== LOOP ======
void loop() {
  // Manejar conexiones BLE
  bleManager.handleConnections();

  // Leer datos de los sensores y procesar las tramas completas
  gnss.readData();
  laser.readData();

  // Leer comandos del serial USB y reenviarlos al BLE
  if (Serial.available()) {
    String command = Serial.readStringUntil('\n');
    command.trim();
    if (command.length() > 0) {
      bleManager.sendData(command);
    }
  }

  // Leer comandos del Bluetooth y reenviarlos al GNSS
  if (bleManager.isNewMessageAvailable()) {
    String command = bleManager.getReceivedData();
    command.trim();
    if (command.length() > 0) {
      gnss.sendCommand(command);
      Serial.print("BT -> GNSS: ");
      Serial.println(command);
    }
    bleManager.acknowledgeMessage();
  }
}