#ifndef RFID_HANDLER_H
#define RFID_HANDLER_H

/**
 * RFID 感應模組
 * 負責與 RC-522 RFID 模組的通訊
 */

#include <Arduino.h>
#include <SPI.h>
#include <MFRC522.h>
#include "state.h"

// RC-522 接腳定義
#define RFID_SS_PIN    5   // GPIO 5 (SDA)
#define RFID_RST_PIN   22  // GPIO 22 (RST)

/**
 * RFID 感應器類別
 */
class RFIDHandler {
private:
  MFRC522 rfid;
  bool initialized;
  
public:
  RFIDHandler() : rfid(RFID_SS_PIN, RFID_RST_PIN), initialized(false) {}
  
  /**
   * 初始化 RFID 模組
   */
  bool initialize() {
    SPI.begin();
    rfid.PCD_Init();
    
    // 驗證初始化
    byte version = rfid.PCD_ReadRegister(MFRC522::VersionReg);
    if ((version != 0x91) && (version != 0x92)) {
      Serial.println("[RFID] Initialization failed!");
      initialized = false;
      return false;
    }
    
    Serial.println("[RFID] Initialized successfully");
    initialized = true;
    return true;
  }
  
  /**
   * 檢查是否有新卡片
   */
  bool isNewCardPresent() {
    if (!initialized) return false;
    return rfid.PICC_IsNewCardPresent();
  }
  
  /**
   * 讀取卡片序列號
   */
  bool readCardSerial() {
    if (!initialized || !rfid.PICC_ReadCardSerial()) {
      return false;
    }
    return true;
  }
  
  /**
   * 取得卡片 UID
   */
  void getUID(uint8_t* outUID, int& outSize) {
    outSize = rfid.uid.size;
    if (outSize > 7) outSize = 7;  // 限制大小
    memcpy(outUID, rfid.uid.uidByte, outSize);
  }
  
  /**
   * 列印卡片 UID（用於除錯）
   */
  void printUID() {
    Serial.print("[RFID] UID: ");
    for (byte i = 0; i < rfid.uid.size; i++) {
      if (rfid.uid.uidByte[i] < 0x10) {
        Serial.print("0");
      }
      Serial.print(rfid.uid.uidByte[i], HEX);
      if (i < rfid.uid.size - 1) {
        Serial.print(":");
      }
    }
    Serial.println();
  }
  
  /**
   * 比對兩個 UID
   */
  bool compareUID(const uint8_t* uid1, int size1, const uint8_t* uid2, int size2) {
    if (size1 != size2) return false;
    
    for (int i = 0; i < size1; i++) {
      if (uid1[i] != uid2[i]) return false;
    }
    
    return true;
  }
  
  /**
   * 比對掃描的卡片與正確答案
   */
  MatchResult validateAnswer() {
    uint8_t scannedUID[7];
    int scannedSize = 0;
    
    getUID(scannedUID, scannedSize);
    
    uint8_t correctUID[7];
    int correctSize = 0;
    
    if (!StateManager::getCorrectUID(correctUID, correctSize)) {
      return MatchResult::NO_MATCH;
    }
    
    if (compareUID(scannedUID, scannedSize, correctUID, correctSize)) {
      return MatchResult::CORRECT;
    } else {
      return MatchResult::INCORRECT;
    }
  }
  
  /**
   * 停止讀取（釋放卡片）
   */
  void halt() {
    if (initialized) {
      rfid.PICC_HaltA();
      rfid.PCD_StopCrypto1();
    }
  }
  
  /**
   * 檢查初始化狀態
   */
  bool isInitialized() const {
    return initialized;
  }
};

#endif
