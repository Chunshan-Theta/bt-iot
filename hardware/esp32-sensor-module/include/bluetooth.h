#ifndef BLUETOOTH_HANDLER_H
#define BLUETOOTH_HANDLER_H

/**
 * 藍牙通訊模組
 * 負責 BLE 連線與指令接收
 */

#include <Arduino.h>
#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#include <BLE2902.h>
#include "state.h"
#include "command.h"

// BLE 服務和特性 UUID
#define SERVICE_UUID           "4fafc201-1fb5-459e-8fcc-c5c9c331914b"
#define CHARACTERISTIC_UUID    "beb5483e-36e1-4688-b7f5-ea07361b26a8"

/**
 * BLE 回調類別
 */
class BLEServerCallbacks : public BLEServerCallbacks {
public:
  void onConnect(BLEServer* pServer) override {
    Serial.println("[BLE] Client connected");
    StateManager::setConnectionState(ConnectionState::CONNECTED);
  }

  void onDisconnect(BLEServer* pServer) override {
    Serial.println("[BLE] Client disconnected");
    StateManager::setConnectionState(ConnectionState::DISCONNECTED);
    // 重新開始廣播
    BLEDevice::startAdvertising();
  }
};

/**
 * 特性寫入回調類別
 */
class CharacteristicCallbacks : public BLECharacteristicCallbacks {
private:
  void (*commandHandler)(const String&);
  
public:
  CharacteristicCallbacks(void (*handler)(const String&)) : commandHandler(handler) {}

  void onWrite(BLECharacteristic* pCharacteristic) override {
    String value = pCharacteristic->getValue();
    if (!value.isEmpty()) {
      Serial.print("[BLE] Received: ");
      Serial.println(value);
      if (commandHandler) {
        commandHandler(value);
      }
    }
  }
};

/**
 * 藍牙處理器類別
 */
class BluetoothHandler {
private:
  BLEServer* pServer;
  BLECharacteristic* pCharacteristic;
  bool initialized;
  void (*onCommandReceived)(const String&);
  
public:
  BluetoothHandler() : pServer(nullptr), pCharacteristic(nullptr), 
                       initialized(false), onCommandReceived(nullptr) {}
  
  /**
   * 初始化藍牙
   * @param onCommand 接收指令的回調函式
   */
  bool initialize(void (*onCommand)(const String&)) {
    onCommandReceived = onCommand;
    
    Serial.println("[BLE] Initializing Bluetooth...");
    
    // 初始化 BLE
    BLEDevice::init("Relisten-001");
    
    // 建立 BLE 伺服器
    pServer = BLEDevice::createServer();
    pServer->setCallbacks(new BLEServerCallbacks());
    
    // 建立服務
    BLEService* pService = pServer->createService(SERVICE_UUID);
    
    // 建立特性
    pCharacteristic = pService->createCharacteristic(
      CHARACTERISTIC_UUID,
      BLECharacteristic::PROPERTY_WRITE | BLECharacteristic::PROPERTY_NOTIFY
    );
    
    // 添加 2902 描述子以支援通知
    pCharacteristic->addDescriptor(new BLE2902());
    
    // 設定特性回調
    pCharacteristic->setCallbacks(new CharacteristicCallbacks(onCommand));
    
    // 啟動服務
    pService->start();
    
    // 啟動廣播
    BLEAdvertising* pAdvertising = BLEDevice::getAdvertising();
    pAdvertising->addServiceUUID(SERVICE_UUID);
    pAdvertising->setScanResponse(true);
    pAdvertising->setMinPreferred(0x0);
    BLEDevice::startAdvertising();
    
    StateManager::setConnectionState(ConnectionState::ADVERTISING);
    initialized = true;
    
    Serial.println("[BLE] Initialized successfully");
    Serial.println("[BLE] Device name: Relisten-001");
    Serial.println("[BLE] Service UUID: " SERVICE_UUID);
    Serial.println("[BLE] Characteristic UUID: " CHARACTERISTIC_UUID);
    
    return true;
  }
  
  /**
   * 傳送回應給客戶端
   * @param message 回應訊息
   */
  void sendResponse(const String& message) {
    if (!initialized || !pCharacteristic) return;
    
    pCharacteristic->setValue(message.c_str());
    pCharacteristic->notify();
    
    Serial.print("[BLE] Sent: ");
    Serial.println(message);
  }
  
  /**
   * 傳送 JSON 回應
   */
  void sendJsonResponse(const String& status, const String& message = "") {
    String response = "{\"status\":\"" + status + "\"";
    if (!message.isEmpty()) {
      response += ",\"message\":\"" + message + "\"";
    }
    response += "}";
    sendResponse(response);
  }
  
  /**
   * 獲取連線狀態
   */
  bool isConnected() {
    return StateManager::getConnectionState() == ConnectionState::CONNECTED;
  }
  
  /**
   * 檢查初始化狀態
   */
  bool isInitialized() const {
    return initialized;
  }
};

#endif
