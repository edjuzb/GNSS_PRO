#ifndef LASER_H
#define LASER_H

#include <Arduino.h>
#include <HardwareSerial.h>
#include "BLEManager.h"

// Pines del láser
#define RXD_LASER 15
#define TXD_LASER 16

class LaserSensor {
  public:
    LaserSensor(HardwareSerial &serialPort, BLEManager &bleManager);
    void begin(uint32_t baudRate = 9600);
    void startContinuousMeasurement();
    void setResolution1mm();
    void readData();
    String getLastDistance();

  private:
    HardwareSerial* _serial;
    BLEManager* _bleManager;
    enum ParseState { FIND_HEADER, READ_DATA, READ_CHECKSUM };
    ParseState currentState;
    byte headerBuffer[2];
    char distanceData[8];
    int dataCount;
    String lastDistance;
};

#endif
