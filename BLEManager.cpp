#include "BLEManager.h"

// Callback class for handling BLE server events
class MyServerCallbacks: public BLEServerCallbacks {
  BLEManager* _bleManager;
public:
  MyServerCallbacks(BLEManager* bleManager) : _bleManager(bleManager) {}
  void onConnect(BLEServer* pServer) { _bleManager->_deviceConnected = true; };
  void onDisconnect(BLEServer* pServer) { _bleManager->_deviceConnected = false; }
};

// Callback class for handling characteristic write events (receiving data)
class MyCallbacks: public BLECharacteristicCallbacks {
  BLEManager* _bleManager;
public:
  MyCallbacks(BLEManager* bleManager) : _bleManager(bleManager) {}
  void onWrite(BLECharacteristic *pCharacteristic) {
    _bleManager->_rxValue = pCharacteristic->getValue();
    _bleManager->_newMessageAvailable = true;
  }
};

BLEManager::BLEManager(const char* deviceName) {
  _deviceName = deviceName;
}

void BLEManager::begin() {
  BLEDevice::init(_deviceName);
  _pServer = BLEDevice::createServer();
  _pServer->setCallbacks(new MyServerCallbacks(this));
  BLEService *pService = _pServer->createService(SERVICE_UUID);
  _pTxCharacteristic = pService->createCharacteristic(
                        CHARACTERISTIC_UUID_TX,
                        BLECharacteristic::PROPERTY_NOTIFY
                      );
  _pTxCharacteristic->addDescriptor(new BLE2902());
  BLECharacteristic *pRxCharacteristic = pService->createCharacteristic(
      CHARACTERISTIC_UUID_RX,
      BLECharacteristic::PROPERTY_WRITE);
  pRxCharacteristic->setCallbacks(new MyCallbacks(this));
  pService->start();
  _pServer->getAdvertising()->start();
  Serial.println("Waiting for a client connection...");
}

void BLEManager::handleConnections() {
  // Disconnecting
  if (!_deviceConnected && _oldDeviceConnected) {
    delay(500);
    _pServer->startAdvertising();
    Serial.println("Restarted advertising");
    _oldDeviceConnected = _deviceConnected;
  }
  // Connecting
  if (_deviceConnected && !_oldDeviceConnected) {
    Serial.println("Device connected!");
    _oldDeviceConnected = _deviceConnected;
  }
}

void BLEManager::sendData(String message) {
  if (_deviceConnected) {
    _pTxCharacteristic->setValue(message.c_str());
    _pTxCharacteristic->notify();
  }
}

String BLEManager::getReceivedData() {
  return _rxValue;
}

bool BLEManager::isConnected() {
  return _deviceConnected;
}

bool BLEManager::isNewMessageAvailable() {
  return _newMessageAvailable;
}

void BLEManager::acknowledgeMessage() {
  _newMessageAvailable = false;
}