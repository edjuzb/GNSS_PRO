#ifndef GNSS_H
#define GNSS_H

#include <Arduino.h>
#include "BLEManager.h"

#define RXD_GNSS 18
#define TXD_GNSS 17

class GNSSModule {
  public:
    GNSSModule(HardwareSerial &serialPort, BLEManager &bleManager);
    void begin(uint32_t baudRate);
    void readData();
    void sendCommand(const String &cmd);

  private:
    HardwareSerial* _serial;
    BLEManager* _bleManager;
    void parseNMEA(String sentence);
};

#endif
