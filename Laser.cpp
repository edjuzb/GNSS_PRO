#include "Laser.h"

const byte continuousMeasurementCmd[] = {0x80, 0x06, 0x03, 0x77};
const byte setResolution_1mm[] = {0xFA, 0x0C, 0x02, 0xF4};

LaserSensor::LaserSensor(HardwareSerial &serialPort, BLEManager &bleManager) 
  : _serial(&serialPort), _bleManager(&bleManager) {
  currentState = FIND_HEADER;
  dataCount = 0;
  lastDistance = "0.00";
}

void LaserSensor::begin(uint32_t baudRate) {
  _serial->begin(baudRate, SERIAL_8N1, RXD_LASER, TXD_LASER);
  delay(1000);
  setResolution1mm();
  startContinuousMeasurement();
}

void LaserSensor::setResolution1mm() {
  _serial->write(setResolution_1mm, sizeof(setResolution_1mm));
  delay(100);
}

void LaserSensor::startContinuousMeasurement() {
  _serial->write(continuousMeasurementCmd, sizeof(continuousMeasurementCmd));
  delay(100);
}

void LaserSensor::readData() {
  while (_serial->available()) {
    byte incomingByte = _serial->read();

    switch (currentState) {
      case FIND_HEADER:
        headerBuffer[0] = headerBuffer[1];
        headerBuffer[1] = incomingByte;
        if (headerBuffer[0] == 0x06 && headerBuffer[1] == 0x83) {
          currentState = READ_DATA;
          dataCount = 0;
        }
        break;

      case READ_DATA:
        distanceData[dataCount++] = (char)incomingByte;
        if (dataCount >= 7) {
          distanceData[7] = '\0';
          lastDistance = String(distanceData);
          String output = "Dist: " + lastDistance + " m";
          Serial.println(output);
          //_bleManager->sendData(output);
          currentState = READ_CHECKSUM;
        }
        break;

      case READ_CHECKSUM:
        currentState = FIND_HEADER;
        break;
    }
  }
}

String LaserSensor::getLastDistance() {
  return lastDistance;
}
