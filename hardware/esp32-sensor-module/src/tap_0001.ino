/**
 * Re:listen 感應器回饋模組 (Sensor Feedback Module)
 * 主程式 - tap_0001.ino
 * 
 * 功能:
 * - 藍牙通訊 (BLE, Web Bluetooth API)
 * - RFID 感應 (RC-522)
 * - 音效播放 (DFPlayer Mini)
 * - LED 視覺回饋
 * - 即時狀態管理
 * 
 * 硬體:
 * - ESP-32 DevKit
 * - RC-522 RFID 模組 (SPI)
 * - DFPlayer Mini (UART2)
 * - WS2812B LED 燈條 (GPIO 25)
 * - 3W 喇叭
 * 
 * 開發者: [Your Name]
 * 日期: 2025-12-09
 */

#include <Arduino.h>
#include <ArduinoJson.h>
#include "state.h"
#include "bluetooth.h"
#include "rfid.h"
#include "audio.h"
#include "led.h"
#include "command.h"

// ============================================================================
// 全域物件宣告
// ============================================================================

BluetoothHandler bluetoothHandler;
RFIDHandler rfidHandler;
AudioHandler audioHandler;
LEDHandler ledHandler;

// 預設卡片 UID 定義（用於開發測試）
const uint8_t DEFAULT_CARD_A[7] = {0x53, 0x17, 0xCA, 0x13, 0x13, 0x00, 0x01};
const uint8_t DEFAULT_CARD_B[7] = {0x53, 0x1D, 0xCA, 0x13, 0x13, 0x00, 0x01};
const uint8_t DEFAULT_CARD_C[7] = {0x53, 0x16, 0xCA, 0x13, 0x13, 0x00, 0x01};
const uint8_t DEFAULT_CARD_D[7] = {0x53, 0x1E, 0xCA, 0x13, 0x13, 0x00, 0x01};
const uint8_t DEFAULT_CARD_E[7] = {0x04, 0x01, 0xC3, 0xBD, 0x31, 0x02, 0x89};

// ============================================================================
// 函式原型
// ============================================================================

void onBluetoothCommandReceived(const String& jsonCommand);
void executeCommand(const Command& command);
void handleRFIDScan();
void updateLED();
void printSystemStatus();
void playCorrectFeedback();
void playIncorrectFeedback();

// ============================================================================
// 初始化
// ============================================================================

void setup() {
  // 初始化 Serial（用於除錯）
  Serial.begin(115200);
  delay(1000);
  
  Serial.println("\n========================================");
  Serial.println("Re:listen Sensor Feedback Module");
  Serial.println("ESP-32 Initialization");
  Serial.println("========================================\n");
  
  // 初始化狀態管理器
  StateManager::initialize();
  Serial.println("[SYSTEM] State manager initialized");
  
  // 初始化各個模組
  if (!rfidHandler.initialize()) {
    Serial.println("[ERROR] RFID initialization failed!");
    StateManager::setError("RFID initialization failed");
  }
  
  if (!audioHandler.initialize()) {
    Serial.println("[ERROR] Audio initialization failed!");
    StateManager::setError("Audio initialization failed");
  }
  
  if (!ledHandler.initialize()) {
    Serial.println("[ERROR] LED initialization failed!");
    StateManager::setError("LED initialization failed");
  }
  
  // 初始化藍牙（最後進行，因為需要其他模組已初始化）
  if (!bluetoothHandler.initialize(onBluetoothCommandReceived)) {
    Serial.println("[ERROR] Bluetooth initialization failed!");
    StateManager::setError("Bluetooth initialization failed");
  }
  
  // 播放啟動提示音
  delay(500);
  audioHandler.playFile(9001);  // 歡迎語
  ledHandler.blink(2, 300);     // 閃爍 LED 提示
  
  Serial.println("\n[SYSTEM] System ready!");
  Serial.println("[SYSTEM] Waiting for Bluetooth connection and commands...\n");
  
  printSystemStatus();
}

// ============================================================================
// 主迴圈
// ============================================================================

void loop() {
  // 更新 LED 狀態（自動關閉）
  ledHandler.update();
  
  // 處理音效回應
  audioHandler.handleResponse();
  
  // 檢查 RFID 感應
  if (StateManager::getPlaybackState() == PlaybackState::WAITING_FOR_SCAN) {
    handleRFIDScan();
  }
  
  // 小延遲以避免 watchdog 觸發
  delay(50);
}

// ============================================================================
// 藍牙命令處理
// ============================================================================

/**
 * 藍牙命令接收回調
 * 由藍牙模組在收到資料時呼叫
 */
void onBluetoothCommandReceived(const String& jsonCommand) {
  Serial.print("[BLUETOOTH] Processing command: ");
  Serial.println(jsonCommand);
  
  // 解析命令
  Command cmd;
  if (!CommandParser::parseCommand(jsonCommand, cmd)) {
    String errorMsg = "Failed to parse command";
    Serial.println("[ERROR] " + errorMsg);
    bluetoothHandler.sendJsonResponse("error", errorMsg);
    StateManager::setError(errorMsg);
    return;
  }
  
  // 驗證命令
  if (!CommandParser::validateCommand(cmd)) {
    String errorMsg = "Invalid command parameters";
    Serial.println("[ERROR] " + errorMsg);
    bluetoothHandler.sendJsonResponse("error", errorMsg);
    StateManager::setError(errorMsg);
    return;
  }
  
  // 執行命令
  executeCommand(cmd);
  
  // 傳送成功回應
  bluetoothHandler.sendJsonResponse("success");
}

/**
 * 執行命令
 */
void executeCommand(const Command& command) {
  switch (command.type) {
    case CommandType::PLAY_QUIZ: {
      Serial.println("[CMD] PLAY_QUIZ");
      Serial.print("      Audio ID: ");
      Serial.println(command.audioId);
      Serial.print("      Correct UID: ");
      for (int i = 0; i < command.correctUIDSize; i++) {
        if (command.correctUID[i] < 0x10) Serial.print("0");
        Serial.print(command.correctUID[i], HEX);
        if (i < command.correctUIDSize - 1) Serial.print(":");
      }
      Serial.println();
      
      // 設定正確答案
      StateManager::setCorrectUID(command.correctUID, command.correctUIDSize);
      
      // 播放題目音效
      audioHandler.playFile(command.audioId);
      
      // 進入等待掃描狀態
      delay(500);  // 等待音效開始播放
      StateManager::setPlaybackState(PlaybackState::WAITING_FOR_SCAN);
      
      Serial.println("[CMD] Ready to scan RFID card");
      break;
    }
    
    case CommandType::PLAY_SOUND: {
      Serial.println("[CMD] PLAY_SOUND");
      Serial.print("      Audio ID: ");
      Serial.println(command.audioId);
      
      audioHandler.playFile(command.audioId);
      break;
    }
    
    case CommandType::SET_VOLUME: {
      Serial.println("[CMD] SET_VOLUME");
      Serial.print("      Volume: ");
      Serial.println(command.volume);
      
      audioHandler.setVolume(command.volume);
      break;
    }
    
    case CommandType::STOP_AUDIO: {
      Serial.println("[CMD] STOP_AUDIO");
      
      audioHandler.stop();
      StateManager::setPlaybackState(PlaybackState::IDLE);
      break;
    }
    
    case CommandType::LED_CONTROL: {
      Serial.println("[CMD] LED_CONTROL");
      Serial.print("      Action: ");
      Serial.println(command.ledOn ? "ON" : "OFF");
      Serial.print("      Duration: ");
      Serial.println(command.ledDuration);
      
      ledHandler.control(command.ledOn, command.ledDuration);
      break;
    }
    
    default:
      Serial.println("[ERROR] Unknown command type");
      break;
  }
}

// ============================================================================
// RFID 感應處理
// ============================================================================

/**
 * 處理 RFID 卡片感應
 */
void handleRFIDScan() {
  // 檢查是否有新卡片
  if (!rfidHandler.isNewCardPresent()) {
    return;
  }
  
  // 讀取卡片序列號
  if (!rfidHandler.readCardSerial()) {
    return;
  }
  
  // 列印 UID 信息
  Serial.println("[RFID] Card detected");
  rfidHandler.printUID();
  
  // 取得掃描的 UID
  uint8_t scannedUID[7];
  int scannedSize;
  rfidHandler.getUID(scannedUID, scannedSize);
  
  // 比對答案
  MatchResult result = rfidHandler.validateAnswer();
  
  // 更新狀態
  StateManager::setLastScannedUID(scannedUID, scannedSize, result);
  
  // 根據比對結果進行回饋
  if (result == MatchResult::CORRECT) {
    Serial.println("[RFID] ✓ CORRECT!");
    
    // 播放物件音效
    audioHandler.playFile(StateManager::getCurrentAudioId());
    
    // 點亮 LED 3 秒
    ledHandler.control(true, 3000);
    
    // 播放正確提示音
    delay(1500);
    audioHandler.playFile(9001);
    
  } else if (result == MatchResult::INCORRECT) {
    Serial.println("[RFID] ✗ INCORRECT");
    
    // 播放物件音效
    audioHandler.playFile(StateManager::getCurrentAudioId());
    
    // 不點亮 LED（只播放音效）
    
    // 播放錯誤提示音
    delay(1500);
    audioHandler.playFile(9002);
    
  } else {
    Serial.println("[RFID] No match");
  }
  
  // 返回空閒狀態（等待下一個指令）
  delay(500);
  StateManager::setPlaybackState(PlaybackState::IDLE);
  
  // 釋放卡片
  rfidHandler.halt();
}

// ============================================================================
// LED 更新
// ============================================================================

/**
 * 更新 LED 狀態（在主迴圈中定期呼叫）
 */
void updateLED() {
  ledHandler.update();
}

// ============================================================================
// 系統狀態
// ============================================================================

/**
 * 列印系統狀態
 */
void printSystemStatus() {
  Serial.println("\n========================================");
  Serial.println("System Status Report");
  Serial.println("========================================");
  
  // 連線狀態
  Serial.print("Connection State: ");
  switch (StateManager::getConnectionState()) {
    case ConnectionState::DISCONNECTED:
      Serial.println("DISCONNECTED");
      break;
    case ConnectionState::ADVERTISING:
      Serial.println("ADVERTISING");
      break;
    case ConnectionState::CONNECTED:
      Serial.println("CONNECTED");
      break;
    case ConnectionState::ERROR:
      Serial.println("ERROR");
      break;
  }
  
  // 播放狀態
  Serial.print("Playback State: ");
  switch (StateManager::getPlaybackState()) {
    case PlaybackState::IDLE:
      Serial.println("IDLE");
      break;
    case PlaybackState::PLAYING:
      Serial.println("PLAYING");
      break;
    case PlaybackState::WAITING_FOR_SCAN:
      Serial.println("WAITING_FOR_SCAN");
      break;
  }
  
  // 音量
  Serial.print("Volume: ");
  Serial.println(StateManager::getCurrentVolume());
  
  // 模組初始化狀態
  Serial.print("RFID Module: ");
  Serial.println(rfidHandler.isInitialized() ? "OK" : "FAIL");
  
  Serial.print("Audio Module: ");
  Serial.println(audioHandler.isInitialized() ? "OK" : "FAIL");
  
  Serial.print("LED Module: ");
  Serial.println(ledHandler.isInitialized() ? "OK" : "FAIL");
  
  Serial.print("Bluetooth Module: ");
  Serial.println(bluetoothHandler.isInitialized() ? "OK" : "FAIL");
  
  // 錯誤狀態
  if (StateManager::hasError()) {
    Serial.print("Last Error: ");
    Serial.println(StateManager::getLastError());
  }
  
  Serial.println("========================================\n");
}

// ============================================================================
// 回饋音效（預留）
// ============================================================================

void playCorrectFeedback() {
  // 播放正確提示音（9001）
  audioHandler.playFile(9001);
  
  // LED 閃爍
  ledHandler.blink(1, 200);
}

void playIncorrectFeedback() {
  // 播放錯誤提示音（9002）
  audioHandler.playFile(9002);
  
  // LED 不閃爍
}
