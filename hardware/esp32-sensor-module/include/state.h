#ifndef STATE_H
#define STATE_H

/**
 * 裝置狀態管理模組
 * 負責管理 ESP-32 的所有狀態變數
 */

#include <Arduino.h>

// 裝置連線狀態
enum class ConnectionState {
  DISCONNECTED,
  ADVERTISING,
  CONNECTED,
  ERROR
};

// 播放狀態
enum class PlaybackState {
  IDLE,
  PLAYING,
  WAITING_FOR_SCAN
};

// 比對結果
enum class MatchResult {
  CORRECT,
  INCORRECT,
  NO_MATCH
};

/**
 * 全域裝置狀態結構
 * 所有狀態集中管理，避免分散的全域變數
 */
struct DeviceState {
  // 連線狀態
  ConnectionState connectionState;
  unsigned long lastActivityTime;
  
  // 播放狀態
  PlaybackState playbackState;
  bool isPlaying;
  unsigned long playStartTime;
  
  // 正確答案設定（由 WebApp 透過藍牙發送）
  uint8_t correctUID[7];
  int correctUIDSize;
  bool hasCorrectUID;
  
  // 當前音效編號
  int currentAudioId;
  int currentVolume;
  
  // 最後掃描的卡片信息
  uint8_t lastScannedUID[7];
  int lastScannedUIDSize;
  MatchResult lastMatchResult;
  unsigned long lastScanTime;
  
  // LED 狀態
  bool ledOn;
  unsigned long ledStartTime;
  int ledDuration;  // 0 = 無持續時間，持續點亮
  
  // 錯誤狀態
  bool hasError;
  String lastError;
};

/**
 * 狀態管理器類別
 * 提供狀態管理的統一介面
 */
class StateManager {
private:
  static DeviceState state;
  
public:
  // 初始化狀態
  static void initialize() {
    state.connectionState = ConnectionState::DISCONNECTED;
    state.playbackState = PlaybackState::IDLE;
    state.isPlaying = false;
    state.playStartTime = 0;
    
    state.correctUIDSize = 0;
    state.hasCorrectUID = false;
    
    state.currentAudioId = 0;
    state.currentVolume = 15;
    
    state.lastScannedUIDSize = 0;
    state.lastMatchResult = MatchResult::NO_MATCH;
    state.lastScanTime = 0;
    
    state.ledOn = false;
    state.ledStartTime = 0;
    state.ledDuration = 0;
    
    state.hasError = false;
    state.lastError = "";
    state.lastActivityTime = millis();
  }
  
  // 連線狀態管理
  static void setConnectionState(ConnectionState newState) {
    state.connectionState = newState;
    state.lastActivityTime = millis();
  }
  
  static ConnectionState getConnectionState() {
    return state.connectionState;
  }
  
  // 播放狀態管理
  static void setPlaybackState(PlaybackState newState) {
    state.playbackState = newState;
    if (newState == PlaybackState::PLAYING) {
      state.isPlaying = true;
      state.playStartTime = millis();
    } else if (newState == PlaybackState::IDLE) {
      state.isPlaying = false;
    }
    state.lastActivityTime = millis();
  }
  
  static PlaybackState getPlaybackState() {
    return state.playbackState;
  }
  
  static bool getIsPlaying() {
    return state.isPlaying;
  }
  
  // 正確答案管理
  static void setCorrectUID(const uint8_t* uid, int size) {
    if (size <= 7) {
      memcpy(state.correctUID, uid, size);
      state.correctUIDSize = size;
      state.hasCorrectUID = true;
      state.lastActivityTime = millis();
    }
  }
  
  static bool getCorrectUID(uint8_t* outUID, int& outSize) {
    if (state.hasCorrectUID) {
      memcpy(outUID, state.correctUID, state.correctUIDSize);
      outSize = state.correctUIDSize;
      return true;
    }
    return false;
  }
  
  static bool hasCorrectUID() {
    return state.hasCorrectUID;
  }
  
  // 音效管理
  static void setCurrentAudioId(int audioId) {
    state.currentAudioId = audioId;
  }
  
  static int getCurrentAudioId() {
    return state.currentAudioId;
  }
  
  static void setCurrentVolume(int volume) {
    if (volume >= 0 && volume <= 30) {
      state.currentVolume = volume;
    }
  }
  
  static int getCurrentVolume() {
    return state.currentVolume;
  }
  
  // 最後掃描信息
  static void setLastScannedUID(const uint8_t* uid, int size, MatchResult result) {
    if (size <= 7) {
      memcpy(state.lastScannedUID, uid, size);
      state.lastScannedUIDSize = size;
      state.lastMatchResult = result;
      state.lastScanTime = millis();
      state.lastActivityTime = millis();
    }
  }
  
  static MatchResult getLastMatchResult() {
    return state.lastMatchResult;
  }
  
  // LED 管理
  static void setLED(bool on, int duration = 0) {
    state.ledOn = on;
    state.ledStartTime = millis();
    state.ledDuration = duration;
    state.lastActivityTime = millis();
  }
  
  static bool getLEDState() {
    return state.ledOn;
  }
  
  static bool shouldLEDTurnOff() {
    if (!state.ledOn || state.ledDuration == 0) {
      return false;
    }
    return (millis() - state.ledStartTime) >= state.ledDuration;
  }
  
  // 錯誤管理
  static void setError(const String& error) {
    state.hasError = true;
    state.lastError = error;
    state.lastActivityTime = millis();
  }
  
  static void clearError() {
    state.hasError = false;
    state.lastError = "";
  }
  
  static bool hasError() {
    return state.hasError;
  }
  
  static String getLastError() {
    return state.lastError;
  }
  
  // 全體狀態取得
  static const DeviceState& getState() {
    return state;
  }
};

// 初始化靜態成員
extern DeviceState StateManager::state;

#endif
