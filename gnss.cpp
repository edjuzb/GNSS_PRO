#include "GNSS.h"

GNSSModule::GNSSModule(HardwareSerial &serialPort, BLEManager &bleManager) : _serial(&serialPort), _bleManager(&bleManager) {}

void GNSSModule::begin(uint32_t baudRate) {
  _serial->begin(baudRate, SERIAL_8N1, RXD_GNSS, TXD_GNSS);
}

void GNSSModule::readData() {
  if (_serial->available()) {
    String nmea = _serial->readStringUntil('\n');
    if (nmea.length() > 0) {
      parseNMEA(nmea);
    }
  }
}

void GNSSModule::sendCommand(const String &cmd) {
  _serial->println(cmd);
  Serial.print(">> Sent to GNSS: ");
  Serial.println(cmd);
}

void GNSSModule::parseNMEA(String sentence) {
  sentence.trim();
  Serial.println(sentence); // Imprime al monitor serial USB
  _bleManager->sendData(sentence + "\r\n"); // Envía la trama completa por Bluetooth

  if (sentence.startsWith("$GPGGA")) {
    Serial.println("GGA (Global Positioning Fix Data)");
  } 
  else if (sentence.startsWith("$GPRMC")) {
    Serial.println("RMC (Recommended Minimum)");
  } 
}
