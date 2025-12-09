/**
 * 狀態管理器靜態成員初始化
 * 必須在 .cpp 檔案中初始化全域靜態變數
 */

#include "../include/state.h"

// 初始化靜態成員
DeviceState StateManager::state = {
  .connectionState = ConnectionState::DISCONNECTED,
  .lastActivityTime = 0,
  .playbackState = PlaybackState::IDLE,
  .isPlaying = false,
  .playStartTime = 0,
  .correctUIDSize = 0,
  .hasCorrectUID = false,
  .currentAudioId = 0,
  .currentVolume = 15,
  .lastScannedUIDSize = 0,
  .lastMatchResult = MatchResult::NO_MATCH,
  .lastScanTime = 0,
  .ledOn = false,
  .ledStartTime = 0,
  .ledDuration = 0,
  .hasError = false,
  .lastError = ""
};
