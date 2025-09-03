#ifndef BLEManager_h
#define BLEManager_h

#include <Arduino.h>
#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#include <BLE2902.h>

#define SERVICE_UUID           "6E400001-B5A3-F393-E0A9-E50E24DCCA9E"
#define CHARACTERISTIC_UUID_RX "6E400002-B5A3-F393-E0A9-E50E24DCCA9E"
#define CHARACTERISTIC_UUID_TX "6E400003-B5A3-F393-E0A9-E50E24DCCA9E"

class BLEManager {
public:
  BLEManager(const char* deviceName);
  void begin();
  void handleConnections();
  void sendData(String message);
  String getReceivedData();
  bool isConnected();
  bool isNewMessageAvailable();
  void acknowledgeMessage();

  // Make these members public so the callback classes can access them
  bool _deviceConnected = false;
  bool _oldDeviceConnected = false;
  bool _newMessageAvailable = false;
  String _rxValue;

private:
  BLEServer* _pServer = NULL;
  BLECharacteristic* _pTxCharacteristic;
  const char* _deviceName;
};

#endif