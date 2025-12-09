#ifndef AUDIO_HANDLER_H
#define AUDIO_HANDLER_H

/**
 * 音效播放模組
 * 負責與 DFPlayer Mini 的通訊與控制
 */

#include <Arduino.h>
#include <HardwareSerial.h>
#include "state.h"

// DFPlayer Mini 接腳定義
#define DFPLAYER_RX_PIN 16  // GPIO 16 (RX2)
#define DFPLAYER_TX_PIN 17  // GPIO 17 (TX2)

/**
 * DFPlayer Mini 協議常數
 */
namespace DFPlayerProtocol {
  const uint8_t START_BYTE = 0x7E;
  const uint8_t END_BYTE = 0xEF;
  const uint8_t VERSION = 0xFF;
  const uint8_t LENGTH = 0x06;
  
  // 命令
  const uint8_t CMD_PLAY_FILE = 0x12;
  const uint8_t CMD_SET_VOLUME = 0x06;
  const uint8_t CMD_STOP = 0x16;
  const uint8_t CMD_PAUSE = 0x0E;
  const uint8_t CMD_RESUME = 0x0D;
  const uint8_t CMD_NEXT = 0x01;
  const uint8_t CMD_PREVIOUS = 0x02;
  const uint8_t CMD_QUERY_STATUS = 0x42;
}

/**
 * 音效播放器類別
 */
class AudioHandler {
private:
  HardwareSerial* serial;
  bool initialized;
  unsigned long lastCommandTime;
  static const unsigned long COMMAND_DELAY = 100;  // 命令間隔（毫秒）
  
public:
  AudioHandler() : initialized(false), lastCommandTime(0) {}
  
  /**
   * 初始化音效播放器
   */
  bool initialize() {
    // 使用 HardwareSerial2（GPIO 16/17）
    serial = &Serial2;
    serial->begin(9600, SERIAL_8N1, DFPLAYER_RX_PIN, DFPLAYER_TX_PIN);
    
    Serial.println("[AUDIO] Initializing DFPlayer...");
    delay(500);  // 等待 DFPlayer 啟動
    
    // 設定初始音量
    setVolume(15);
    delay(200);
    
    initialized = true;
    Serial.println("[AUDIO] Initialized successfully");
    return true;
  }
  
  /**
   * 播放指定的音效檔案
   * @param audioId 音效檔案編號 (1-9999)
   */
  void playFile(int audioId) {
    if (!initialized) return;
    if (audioId < 1 || audioId > 9999) {
      Serial.println("[AUDIO] Invalid audio ID");
      return;
    }
    
    waitForCommandDelay();
    
    // DFPlayer 協議: 檔案編號使用 2 個位元組（高位優先）
    uint8_t highByte = audioId >> 8;
    uint8_t lowByte = audioId & 0xFF;
    
    sendCommand(DFPlayerProtocol::CMD_PLAY_FILE, highByte, lowByte);
    
    StateManager::setPlaybackState(PlaybackState::PLAYING);
    StateManager::setCurrentAudioId(audioId);
    
    Serial.print("[AUDIO] Playing file: ");
    Serial.println(audioId);
  }
  
  /**
   * 停止播放
   */
  void stop() {
    if (!initialized) return;
    
    waitForCommandDelay();
    sendCommand(DFPlayerProtocol::CMD_STOP, 0, 0);
    
    StateManager::setPlaybackState(PlaybackState::IDLE);
    Serial.println("[AUDIO] Stopped");
  }
  
  /**
   * 設定音量 (0-30)
   */
  void setVolume(int volume) {
    if (!initialized) return;
    if (volume < 0) volume = 0;
    if (volume > 30) volume = 30;
    
    waitForCommandDelay();
    sendCommand(DFPlayerProtocol::CMD_SET_VOLUME, 0, (uint8_t)volume);
    
    StateManager::setCurrentVolume(volume);
    Serial.print("[AUDIO] Volume set to: ");
    Serial.println(volume);
  }
  
  /**
   * 暫停播放
   */
  void pause() {
    if (!initialized) return;
    
    waitForCommandDelay();
    sendCommand(DFPlayerProtocol::CMD_PAUSE, 0, 0);
    
    Serial.println("[AUDIO] Paused");
  }
  
  /**
   * 繼續播放
   */
  void resume() {
    if (!initialized) return;
    
    waitForCommandDelay();
    sendCommand(DFPlayerProtocol::CMD_RESUME, 0, 0);
    
    StateManager::setPlaybackState(PlaybackState::PLAYING);
    Serial.println("[AUDIO] Resumed");
  }
  
  /**
   * 查詢播放狀態
   */
  void queryStatus() {
    if (!initialized) return;
    
    waitForCommandDelay();
    sendCommand(DFPlayerProtocol::CMD_QUERY_STATUS, 0, 0);
  }
  
  /**
   * 檢查是否有回應訊息（用於檢測播放狀態）
   */
  void handleResponse() {
    if (!initialized || !serial->available()) return;
    
    uint8_t buffer[10];
    int count = 0;
    
    while (serial->available() && count < 10) {
      buffer[count++] = serial->read();
    }
    
    // 解析回應（簡化版）
    if (count > 0) {
      Serial.print("[AUDIO] Response received: ");
      for (int i = 0; i < count; i++) {
        Serial.print(buffer[i], HEX);
        Serial.print(" ");
      }
      Serial.println();
    }
  }
  
  /**
   * 檢查初始化狀態
   */
  bool isInitialized() const {
    return initialized;
  }

private:
  /**
   * 發送指令到 DFPlayer
   * DFPlayer 協議格式:
   * [START] [VERSION] [LENGTH] [CMD] [FEEDBACK] [DATA_H] [DATA_L] [CHECKSUM] [END]
   * [0x7E]  [0xFF]    [0x06]   [CMD] [0x00]     [DATA_H] [DATA_L] [CHK]     [0xEF]
   */
  void sendCommand(uint8_t command, uint8_t dataHigh, uint8_t dataLow) {
    uint8_t buf[10];
    buf[0] = DFPlayerProtocol::START_BYTE;
    buf[1] = DFPlayerProtocol::VERSION;
    buf[2] = DFPlayerProtocol::LENGTH;
    buf[3] = command;
    buf[4] = 0x00;  // 不需要回應
    buf[5] = dataHigh;
    buf[6] = dataLow;
    
    // 計算校驗和
    uint16_t sum = 0;
    for (int i = 1; i < 7; i++) {
      sum += buf[i];
    }
    sum = -sum;  // 二的補數
    buf[7] = sum >> 8;
    buf[8] = sum & 0xFF;
    buf[9] = DFPlayerProtocol::END_BYTE;
    
    // 傳送
    serial->write(buf, 10);
    lastCommandTime = millis();
  }
  
  /**
   * 等待命令延遲
   * DFPlayer 需要時間處理命令
   */
  void waitForCommandDelay() {
    unsigned long elapsed = millis() - lastCommandTime;
    if (elapsed < COMMAND_DELAY) {
      delay(COMMAND_DELAY - elapsed);
    }
  }
};

#endif
