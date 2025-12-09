# API 與通訊協議規範

## 通訊概述

### 通訊方式
- **協議**: Bluetooth Low Energy (BLE)
- **方向**: APP → ESP-32（單向，初期版本）
- **資料格式**: JSON over BLE
- **編碼**: UTF-8

### BLE 服務定義

```typescript
export class BleServiceDefinition {
  // Service UUID (需依實際 ESP-32 設定)
  static readonly serviceUuid = '4fafc201-1fb5-459e-8fcc-c5c9c331914b';
  
  // Characteristic UUID for sending commands
  static readonly commandCharacteristicUuid = 'beb5483e-36e1-4688-b7f5-ea07361b26a8';
  
  // Characteristic UUID for receiving responses (預留)
  static readonly responseCharacteristicUuid = 'beb5483e-36e1-4688-b7f5-ea07361b26a9';
}
```

## 指令格式

### 通用指令結構

所有指令遵循以下 JSON 結構：

```typescript
interface BaseCommand {
  command: string;      // 指令類型
  timestamp?: number;   // 時間戳記（可選）
}
```

## 指令定義

### 1. PLAY_QUIZ - 播放互動題目

**用途**: 播放題目音效並設定正確答案的 UID

**APP → ESP-32**

```json
{
  "command": "PLAY_QUIZ",
  "audioId": 1,
  "correctUID": "53:17:CA:13:13:00:01"
}
```

**欄位說明**:

| 欄位 | 型別 | 必填 | 說明 |
|------|------|------|------|
| command | string | ✓ | 固定為 "PLAY_QUIZ" |
| audioId | integer | ✓ | 音效檔案編號 (1-9999) |
| correctUID | string | ✓ | 正確答案的 UID（冒號分隔的十六進位） |

**硬體行為**:
1. 播放指定的音效檔案
2. 設定 `correctUID` 為當前正確答案
3. 進入等待 RFID 感應狀態
4. 感應到任何卡片時：
   - 播放該卡片對應的音效
   - 若 UID 匹配 → 點亮 LED 燈條
   - 若 UID 不匹配 → 不點亮 LED

**TypeScript 型別**:

```typescript
interface PlayQuizCommand extends BaseCommand {
  command: 'PLAY_QUIZ';
  audioId: number;
  correctUID: string;
}
```

**TypeScript 實作**:

```typescript
class PlayQuizCommand implements Command {
  readonly commandType = 'PLAY_QUIZ';
  readonly audioId: AudioFileId;
  readonly correctUid: Uid;

  constructor(audioId: AudioFileId, correctUid: Uid) {
    this.audioId = audioId;
    this.correctUid = correctUid;
  }

  toJson(): Record<string, unknown> {
    return {
      command: this.commandType,
      audioId: this.audioId.value,
      correctUID: this.correctUid.toHexString(),
    };
  }
}
```

### 2. PLAY_SOUND - 播放音效

**用途**: 單純播放指定音效，不設定答案驗證

**APP → ESP-32**

```json
{
  "command": "PLAY_SOUND",
  "audioId": 3
}
```

**欄位說明**:

| 欄位 | 型別 | 必填 | 說明 |
|------|------|------|------|
| command | string | ✓ | 固定為 "PLAY_SOUND" |
| audioId | integer | ✓ | 音效檔案編號 (1-9999) |

**硬體行為**:
1. 播放指定的音效檔案
2. 不修改當前的正確答案設定

**TypeScript 型別**:

```typescript
interface PlaySoundCommand extends BaseCommand {
  command: 'PLAY_SOUND';
  audioId: number;
}
```

### 3. SET_VOLUME - 設定音量

**用途**: 調整 DFPlayer 的音量

**APP → ESP-32**

```json
{
  "command": "SET_VOLUME",
  "volume": 20
}
```

**欄位說明**:

| 欄位 | 型別 | 必填 | 說明 |
|------|------|------|------|
| command | string | ✓ | 固定為 "SET_VOLUME" |
| volume | integer | ✓ | 音量值 (0-30) |

**硬體行為**:
1. 設定 DFPlayer 音量為指定值
2. 音量範圍: 0（靜音）~ 30（最大）

**TypeScript 型別**:

```typescript
interface SetVolumeCommand extends BaseCommand {
  command: 'SET_VOLUME';
  volume: number;  // 0-30
}
```

### 4. STOP_AUDIO - 停止播放

**用途**: 停止當前正在播放的音效

**APP → ESP-32**

```json
{
  "command": "STOP_AUDIO"
}
```

**欄位說明**:

| 欄位 | 型別 | 必填 | 說明 |
|------|------|------|------|
| command | string | ✓ | 固定為 "STOP_AUDIO" |

**硬體行為**:
1. 停止 DFPlayer 播放
2. 清除正確答案設定

### 5. LED_CONTROL - 控制 LED（測試用）

**用途**: 直接控制 LED 燈條（用於測試或演示）

**APP → ESP-32**

```json
{
  "command": "LED_CONTROL",
  "action": "ON",
  "duration": 3000
}
```

**欄位說明**:

| 欄位 | 型別 | 必填 | 說明 |
|------|------|------|------|
| command | string | ✓ | 固定為 "LED_CONTROL" |
| action | string | ✓ | "ON" 或 "OFF" |
| duration | integer | ✗ | 持續時間（毫秒），0 表示持續點亮 |

**硬體行為**:
1. 根據 `action` 開啟或關閉 LED
2. 若設定 `duration`，則在指定時間後自動關閉

## 回應格式（預留）

### 通用回應結構

```typescript
interface BaseResponse {
  status: 'success' | 'error';
  message?: string;
  timestamp: number;
}
```

### 裝置狀態回應（預留）

```json
{
  "type": "DEVICE_STATUS",
  "status": "success",
  "data": {
    "isPlaying": false,
    "currentVolume": 20,
    "batteryLevel": 85,
    "lastScannedUID": "53:17:CA:13:13:00:01"
  },
  "timestamp": 1701234567890
}
```

### RFID 感應事件（預留）

```json
{
  "type": "RFID_SCANNED",
  "status": "success",
  "data": {
    "uid": "53:17:CA:13:13:00:01",
    "isCorrect": true,
    "audioId": 1
  },
  "timestamp": 1701234567890
}
```

## 錯誤處理

### 錯誤回應格式（預留）

```json
{
  "status": "error",
  "errorCode": "INVALID_AUDIO_ID",
  "message": "Audio ID must be between 1 and 9999",
  "timestamp": 1701234567890
}
```

### 錯誤代碼定義

| 錯誤代碼 | 說明 |
|---------|------|
| INVALID_COMMAND | 無效的指令類型 |
| INVALID_AUDIO_ID | 無效的音效檔案 ID |
| INVALID_UID | 無效的 UID 格式 |
| INVALID_VOLUME | 音量值超出範圍 |
| DEVICE_BUSY | 裝置忙碌中 |
| AUDIO_FILE_NOT_FOUND | 音效檔案不存在 |
| BLUETOOTH_ERROR | 藍牙通訊錯誤 |

## 序列化與反序列化

### Dart 端實作

```typescript
class CommandSerializer {
  static serialize(command: Command): string {
    return JSON.stringify(command.toJson());
  }

  static deserialize(jsonString: string): Command {
    const data = JSON.parse(jsonString) as Record<string, unknown>;
    const commandType = data['command'] as string;

    switch (commandType) {
      case 'PLAY_QUIZ':
        return PlayQuizCommand.fromJson(data);
      case 'PLAY_SOUND':
        return PlaySoundCommand.fromJson(data);
      case 'SET_VOLUME':
        return SetVolumeCommand.fromJson(data);
      case 'STOP_AUDIO':
        return StopAudioCommand.fromJson(data);
      case 'LED_CONTROL':
        return LedControlCommand.fromJson(data);
      default:
        throw new UnknownCommandException(commandType);
    }
  }
}
```

### C++ 端實作（ESP-32）

```cpp
#include <ArduinoJson.h>

class CommandParser {
public:
  static bool parseCommand(const String& jsonString, CommandData& outCommand) {
    StaticJsonDocument<256> doc;
    DeserializationError error = deserializeJson(doc, jsonString);
    
    if (error) {
      Serial.print("JSON parse error: ");
      Serial.println(error.c_str());
      return false;
    }
    
    const char* command = doc["command"];
    
    if (strcmp(command, "PLAY_QUIZ") == 0) {
      outCommand.type = CMD_PLAY_QUIZ;
      outCommand.audioId = doc["audioId"];
      parseUID(doc["correctUID"], outCommand.correctUID);
      return true;
    }
    else if (strcmp(command, "PLAY_SOUND") == 0) {
      outCommand.type = CMD_PLAY_SOUND;
      outCommand.audioId = doc["audioId"];
      return true;
    }
    else if (strcmp(command, "SET_VOLUME") == 0) {
      outCommand.type = CMD_SET_VOLUME;
      outCommand.volume = doc["volume"];
      return true;
    }
    else if (strcmp(command, "STOP_AUDIO") == 0) {
      outCommand.type = CMD_STOP_AUDIO;
      return true;
    }
    else if (strcmp(command, "LED_CONTROL") == 0) {
      outCommand.type = CMD_LED_CONTROL;
      const char* action = doc["action"];
      outCommand.ledOn = (strcmp(action, "ON") == 0);
      outCommand.duration = doc["duration"] | 0;
      return true;
    }
    
    return false;
  }

private:
  static void parseUID(const char* uidString, byte* outUID) {
    // 解析格式: "53:17:CA:13:13:00:01"
    int idx = 0;
    char* token = strtok((char*)uidString, ":");
    while (token != NULL && idx < 7) {
      outUID[idx++] = (byte)strtol(token, NULL, 16);
      token = strtok(NULL, ":");
    }
  }
};

enum CommandType {
  CMD_PLAY_QUIZ,
  CMD_PLAY_SOUND,
  CMD_SET_VOLUME,
  CMD_STOP_AUDIO,
  CMD_LED_CONTROL
};

struct CommandData {
  CommandType type;
  int audioId;
  byte correctUID[7];
  int volume;
  bool ledOn;
  unsigned long duration;
};
```

## 資料驗證

### Web App 端驗證規則

```typescript
class CommandValidator {
  static validate(command: Command): boolean {
    if (command instanceof PlayQuizCommand) {
      return this._validatePlayQuiz(command);
    } else if (command instanceof PlaySoundCommand) {
      return this._validatePlaySound(command);
    } else if (command instanceof SetVolumeCommand) {
      return this._validateSetVolume(command);
    }
    return true;
  }

  private static _validatePlayQuiz(cmd: PlayQuizCommand): boolean {
    return cmd.audioId.isValid && cmd.correctUid.size === 7;
  }

  private static _validatePlaySound(cmd: PlaySoundCommand): boolean {
    return cmd.audioId.isValid;
  }

  private static _validateSetVolume(cmd: SetVolumeCommand): boolean {
    return cmd.isValid; // 0-30
  }
}
```

### ESP-32 端驗證

```cpp
bool validateAudioId(int audioId) {
  return audioId >= 1 && audioId <= 9999;
}

bool validateVolume(int volume) {
  return volume >= 0 && volume <= 30;
}

bool validateUID(byte* uid, int size) {
  return size == 7;
}
```

## 通訊流程範例

### 範例 1: 完整互動題庫流程

```
1. APP 連接至 ESP-32
   BLE Connect → Device: "Relisten-001"

2. APP 發送題目指令
   → {
       "command": "PLAY_QUIZ",
       "audioId": 1,
       "correctUID": "53:17:CA:13:13:00:01"
     }

3. ESP-32 播放題目音效
   DFPlayer.play(1)

4. 使用者放置物件（正確答案：鬧鐘）
   RFID 感應到: 53:17:CA:13:13:00:01

5. ESP-32 播放物件音效
   DFPlayer.play(1)

6. ESP-32 比對 UID → 正確
   LED 點亮 3 秒

7. （預留）ESP-32 回傳結果
   ← {
       "type": "RFID_SCANNED",
       "data": {
         "uid": "53:17:CA:13:13:00:01",
         "isCorrect": true
       }
     }
```

### 範例 2: 音效學習模式

```
1. APP 發送播放音效指令
   → {
       "command": "PLAY_SOUND",
       "audioId": 3
     }

2. ESP-32 播放音效
   DFPlayer.play(3)

3. 使用者可重複感應物件聽音效
   （不進行對錯判斷）
```

## 效能考量

### 指令傳輸
- 單一指令大小: < 256 bytes
- 建議間隔: ≥ 100ms
- 超時時間: 5 秒

### 藍牙連線
- MTU: 預設 23 bytes，可協商至 512 bytes
- 連線間隔: 建議 100ms
- 掃描超時: 10 秒

## 版本控制

### API 版本

當前版本: **v1.0.0**

未來若需擴充，可在指令中加入版本欄位：

```json
{
  "apiVersion": "1.0.0",
  "command": "PLAY_QUIZ",
  ...
}
```

## 安全性

### 初期版本
- 本地藍牙通訊，無加密需求
- 無敏感資料傳輸

### 未來考量
- BLE 配對機制
- 指令簽章驗證
- 傳輸加密

