#ifndef COMMAND_H
#define COMMAND_H

/**
 * 指令解析與處理模組
 * 負責解析來自 WebApp 的 JSON 指令
 */

#include <Arduino.h>
#include <ArduinoJson.h>

// 指令型別
enum class CommandType {
  PLAY_QUIZ,         // 播放題目 + 設定正確答案
  PLAY_SOUND,        // 播放音效
  SET_VOLUME,        // 設定音量
  STOP_AUDIO,        // 停止播放
  LED_CONTROL,       // 控制 LED
  UNKNOWN
};

/**
 * 指令資料結構
 */
struct Command {
  CommandType type;
  int audioId;
  uint8_t correctUID[7];
  int correctUIDSize;
  int volume;
  bool ledOn;
  int ledDuration;
  String rawJson;
};

/**
 * 指令解析器類別
 */
class CommandParser {
public:
  /**
   * 解析 JSON 字串為指令結構
   * @param jsonString JSON 字串
   * @param outCommand 輸出的指令結構
   * @return 是否成功解析
   */
  static bool parseCommand(const String& jsonString, Command& outCommand) {
    StaticJsonDocument<512> doc;
    DeserializationError error = deserializeJson(doc, jsonString);
    
    if (error) {
      Serial.print("[ERROR] JSON parse failed: ");
      Serial.println(error.c_str());
      return false;
    }
    
    // 取得指令型別
    const char* commandStr = doc["command"];
    if (!commandStr) {
      Serial.println("[ERROR] Command field missing");
      return false;
    }
    
    outCommand.rawJson = jsonString;
    
    // 根據指令型別進行解析
    if (strcmp(commandStr, "PLAY_QUIZ") == 0) {
      return parsePlayQuiz(doc, outCommand);
    } else if (strcmp(commandStr, "PLAY_SOUND") == 0) {
      return parsePlaySound(doc, outCommand);
    } else if (strcmp(commandStr, "SET_VOLUME") == 0) {
      return parseSetVolume(doc, outCommand);
    } else if (strcmp(commandStr, "STOP_AUDIO") == 0) {
      outCommand.type = CommandType::STOP_AUDIO;
      return true;
    } else if (strcmp(commandStr, "LED_CONTROL") == 0) {
      return parseLedControl(doc, outCommand);
    }
    
    outCommand.type = CommandType::UNKNOWN;
    return false;
  }
  
  /**
   * 將 UID 十六進位字串解析為位元組陣列
   * @param uidString 格式: "53:17:CA:13:13:00:01"
   * @param outUID 輸出的位元組陣列
   * @param maxSize 最大大小
   * @return 實際大小
   */
  static int parseUID(const String& uidString, uint8_t* outUID, int maxSize) {
    int idx = 0;
    int start = 0;
    
    for (int i = 0; i <= uidString.length() && idx < maxSize; i++) {
      if (i == uidString.length() || uidString[i] == ':') {
        if (i > start) {
          String hexByte = uidString.substring(start, i);
          outUID[idx++] = (uint8_t)strtol(hexByte.c_str(), nullptr, 16);
        }
        start = i + 1;
      }
    }
    
    return idx;
  }
  
  /**
   * 驗證指令
   */
  static bool validateCommand(const Command& cmd) {
    switch (cmd.type) {
      case CommandType::PLAY_QUIZ:
        return cmd.audioId >= 1 && cmd.audioId <= 9999 && cmd.correctUIDSize == 7;
      case CommandType::PLAY_SOUND:
        return cmd.audioId >= 1 && cmd.audioId <= 9999;
      case CommandType::SET_VOLUME:
        return cmd.volume >= 0 && cmd.volume <= 30;
      case CommandType::STOP_AUDIO:
        return true;
      case CommandType::LED_CONTROL:
        return true;
      default:
        return false;
    }
  }

private:
  /**
   * 解析 PLAY_QUIZ 指令
   * 期望格式:
   * {
   *   "command": "PLAY_QUIZ",
   *   "audioId": 1,
   *   "correctUID": "53:17:CA:13:13:00:01"
   * }
   */
  static bool parsePlayQuiz(const JsonDocument& doc, Command& outCommand) {
    if (!doc.containsKey("audioId") || !doc.containsKey("correctUID")) {
      Serial.println("[ERROR] PLAY_QUIZ missing required fields");
      return false;
    }
    
    outCommand.type = CommandType::PLAY_QUIZ;
    outCommand.audioId = doc["audioId"].as<int>();
    
    String uidStr = doc["correctUID"].as<String>();
    outCommand.correctUIDSize = parseUID(uidStr, outCommand.correctUID, 7);
    
    if (outCommand.correctUIDSize != 7) {
      Serial.println("[ERROR] Invalid UID format");
      return false;
    }
    
    return true;
  }
  
  /**
   * 解析 PLAY_SOUND 指令
   * 期望格式:
   * {
   *   "command": "PLAY_SOUND",
   *   "audioId": 3
   * }
   */
  static bool parsePlaySound(const JsonDocument& doc, Command& outCommand) {
    if (!doc.containsKey("audioId")) {
      Serial.println("[ERROR] PLAY_SOUND missing audioId field");
      return false;
    }
    
    outCommand.type = CommandType::PLAY_SOUND;
    outCommand.audioId = doc["audioId"].as<int>();
    
    return true;
  }
  
  /**
   * 解析 SET_VOLUME 指令
   * 期望格式:
   * {
   *   "command": "SET_VOLUME",
   *   "volume": 20
   * }
   */
  static bool parseSetVolume(const JsonDocument& doc, Command& outCommand) {
    if (!doc.containsKey("volume")) {
      Serial.println("[ERROR] SET_VOLUME missing volume field");
      return false;
    }
    
    outCommand.type = CommandType::SET_VOLUME;
    outCommand.volume = doc["volume"].as<int>();
    
    return true;
  }
  
  /**
   * 解析 LED_CONTROL 指令
   * 期望格式:
   * {
   *   "command": "LED_CONTROL",
   *   "action": "ON",
   *   "duration": 3000
   * }
   */
  static bool parseLedControl(const JsonDocument& doc, Command& outCommand) {
    if (!doc.containsKey("action")) {
      Serial.println("[ERROR] LED_CONTROL missing action field");
      return false;
    }
    
    outCommand.type = CommandType::LED_CONTROL;
    
    String action = doc["action"].as<String>();
    outCommand.ledOn = (action == "ON");
    outCommand.ledDuration = doc.containsKey("duration") ? 
                             doc["duration"].as<int>() : 0;
    
    return true;
  }
};

#endif
