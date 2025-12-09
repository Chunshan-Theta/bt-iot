# 系統架構規範

## 整體架構

```
┌─────────────────────────────────────────────────────────┐
│                    控制端應用程式                          │
│                  (Next.js/React)                         │
│  ┌──────────────┐  ┌──────────────┐  ┌──────────────┐  │
│  │  UI Layer    │  │ Business     │  │  Data Layer  │  │
│  │              │←→│  Logic       │←→│              │  │
│  │  (React)     │  │  Layer       │  │ (Repository) │  │
│  └──────────────┘  └──────────────┘  └──────────────┘  │
│                          ↓                               │
│                  ┌──────────────┐                        │
│                  │  Bluetooth   │                        │
│                  │  Service     │                        │
│                  │  (Web API)   │                        │
│                  └──────────────┘                        │
└─────────────────────────┬───────────────────────────────┘
                          │ Bluetooth LE (Web Bluetooth API)
                          ↓
┌─────────────────────────────────────────────────────────┐
│              感應器回饋模組 (ESP-32)                       │
│                                                         │
│  ┌──────────────┐  ┌──────────────┐  ┌──────────────┐   │
│  │  Bluetooth   │  │  Main        │  │  Hardware    │   │
│  │  Handler     │→ │  Controller  │→ │  Controller  │   │
│  └──────────────┘  └──────────────┘  └──────────────┘   │
│                                          ↓              │
│                    ┌─────────────────────────────┐      │
│                    │  RC-522  │ DFPlayer │ LED   │      │
│                    │  (RFID)  │ (Audio)  │ Strip │      │
│                    └─────────────────────────────┘      │
└─────────────────────────────────────────────────────────┘
                          ↑
                          │ RFID (NFC)
                          │
           ┌──────────────────────────┐
           │  按鈕發聲物件             │
           │  (Arduino Nano + Ntag)  │
           └──────────────────────────┘
```

## 通訊架構

### 藍牙通訊協議

**方向**: APP → ESP-32 (單向，初期版本)

**通訊模式**: Bluetooth Low Energy (BLE)

**資料格式**: JSON

## 軟體架構（Next.js Web App）

### 分層架構

```
┌─────────────────────────────────────┐
│         Presentation Layer          │  ← React Components, Pages, State Management
├─────────────────────────────────────┤
│         Application Layer           │  ← Use Cases, Business Logic, Hooks
├─────────────────────────────────────┤
│           Domain Layer              │  ← Entities, Interfaces, Types
├─────────────────────────────────────┤
│        Infrastructure Layer         │  ← Web Bluetooth API, Storage, External APIs
└─────────────────────────────────────┘
```

### 核心模組

#### 1. Presentation Layer

```
app/ (Next.js App Router)
├── (auth)/
│   └── login/
│       └── page.tsx
├── (main)/
│   ├── page.tsx                    # 板塊選擇
│   ├── self-learning/
│   │   └── page.tsx
│   ├── interactive-quiz/
│   │   └── page.tsx
│   ├── sound-learning/
│   │   └── page.tsx
│   └── audio-player/
│       └── page.tsx
└── layout.tsx

components/
├── ui/                             # 基礎 UI 元件
│   ├── button.tsx
│   ├── card.tsx
│   └── input.tsx
├── features/
│   ├── bluetooth/
│   │   ├── device-scanner.tsx
│   │   └── connection-status.tsx
│   ├── quiz/
│   │   ├── quiz-item.tsx
│   │   └── quiz-session.tsx
│   └── sound/
│       ├── sound-card.tsx
│       └── audio-player.tsx
└── layout/
    ├── header.tsx
    └── navigation.tsx

hooks/
├── use-bluetooth.ts
├── use-quiz-session.ts
└── use-device-connection.ts
```

#### 2. Application Layer

```
lib/
├── application/
│   ├── use-cases/
│   │   ├── connect-device.use-case.ts
│   │   ├── send-quiz-command.use-case.ts
│   │   ├── play-sound.use-case.ts
│   │   └── validate-answer.use-case.ts
│   └── services/
│       ├── bluetooth.service.ts
│       └── audio.service.ts
```

#### 3. Domain Layer

```
lib/
├── domain/
│   ├── entities/
│   │   ├── sound-object.ts
│   │   ├── quiz-item.ts
│   │   ├── ntag-card.ts
│   │   └── device-info.ts
│   ├── repositories/
│   │   ├── bluetooth.repository.ts
│   │   └── quiz.repository.ts
│   └── value-objects/
│       ├── uid.ts
│       └── audio-file-id.ts
```

#### 4. Infrastructure Layer

```
lib/
├── infrastructure/
│   ├── bluetooth/
│   │   ├── web-bluetooth-manager.ts
│   │   ├── command-builder.ts
│   │   └── device-scanner.ts
│   ├── storage/
│   │   ├── local-storage.ts
│   │   └── session-storage.ts
│   └── repositories/
│       ├── bluetooth-repository.impl.ts
│       └── quiz-repository.impl.ts
```

## 硬體架構（ESP-32 / Arduino）

### 程式結構

基於實際的 Arduino `.ino` 文件結構：

```cpp
// 主程式檔案
tap_0001.ino
├── 標頭檔引入
│   ├── SPI.h              // SPI 通訊
│   ├── MFRC522.h          // RFID 模組
│   ├── HardwareSerial.h   // 硬體序列埠
│   └── DFRobotDFPlayerMini.h  // DFPlayer 音效模組
├── 硬體定義
│   ├── SS_PIN (GPIO 5)    // RFID SDA 接腳
│   └── RST_PIN (GPIO 22)  // RFID RST 接腳
├── 全域變數
│   ├── MFRC522 rfid       // RFID 物件
│   ├── HardwareSerial mp3Serial(2)  // 音效序列埠
│   ├── DFRobotDFPlayerMini dfplayer // 音效播放器
│   ├── bool isPlaying     // 播放狀態
│   └── byte cardA/B/C/D/E[7]  // 卡片 UID 定義
└── 核心函式
    ├── setup()            // 初始化
    ├── loop()             // 主迴圈
    └── compareUID()       // UID 比對函式
```

### 當前實作狀態

**已實作功能**:
- ✅ RFID 感應（MFRC522）
- ✅ 音效播放（DFPlayer Mini）
- ✅ UID 比對與音效對應
- ✅ 播放狀態管理

**待擴展功能**（第一版需完成）:
- ⏳ 藍牙通訊（Web Bluetooth API 整合）
- ⏳ LED 燈條控制（視覺回饋）
- ⏳ JSON 指令解析
- ⏳ 動態 UID 設定（由 APP 指定正確答案）

### 核心控制流程

#### 當前流程（基礎版）

```
系統啟動 (setup)
    ↓
初始化 RFID 模組
    ↓
初始化 DFPlayer
    ↓
進入主迴圈 (loop)
    ↓
檢查播放狀態
    ├─ 正在播放 → 等待播放完成
    └─ 未播放 → 檢查 RFID 感應
         ↓
    感應到卡片
         ↓
    讀取 UID
         ↓
    比對預設卡片 (A/B/C/D/E)
         ↓
    播放對應音效 (0001-0005)
         ↓
    設定播放狀態
         ↓
    返回主迴圈
```

#### 擴展流程（完整版 - 需實作）

```
Web App 發送藍牙指令
    ↓
ESP-32 接收指令
    ↓
解析 JSON 指令
    ├─ PLAY_QUIZ → 設定正確 UID + 播放題目音效
    ├─ PLAY_SOUND → 播放指定音效
    └─ SET_VOLUME → 調整音量
    ↓
等待 RFID 感應
    ↓
感應到卡片
    ↓
播放物件音效（不論對錯）
    ↓
比對 UID
    ├─ 正確 → 點亮 LED 燈條
    └─ 錯誤 → 無動作
    ↓
返回等待狀態
```

### 程式碼擴展建議

基於現有的 `tap_0001.ino`，建議擴展為以下結構：

```cpp
// 建議的擴展結構
tap_0001.ino
├── 標頭檔引入（現有）
├── 硬體定義（現有）
├── 藍牙通訊模組（新增）
│   ├── BluetoothSerial SerialBT
│   ├── void initBluetooth()
│   └── void handleBluetoothCommand()
├── LED 控制模組（新增）
│   ├── #define LED_PIN 25
│   ├── void initLED()
│   └── void setLED(bool state, int duration)
├── 指令處理模組（新增）
│   ├── struct CommandData
│   ├── bool parseCommand(String json)
│   └── void executeCommand(CommandData cmd)
├── 狀態管理（擴展）
│   ├── byte currentCorrectUID[7]
│   ├── int currentCorrectUIDSize
│   └── bool waitingForAnswer
└── 核心函式（擴展）
    ├── setup()  // 加入藍牙、LED 初始化
    └── loop()   // 加入藍牙指令處理
```

## 狀態管理

### Web App 端狀態

```typescript
interface AppState {
  connectionState: DeviceConnectionState;
  currentQuizSession: QuizSession | null;
  availableSounds: SoundObject[];
  currentUser: User | null;
}

enum DeviceConnectionState {
  Disconnected = 'disconnected',
  Scanning = 'scanning',
  Connecting = 'connecting',
  Connected = 'connected',
  Disconnecting = 'disconnecting',
  Error = 'error',
}
```

### 硬體端狀態

#### 當前實作狀態（基礎版）

```cpp
// 當前 tap_0001.ino 中的狀態變數
bool isPlaying = false;  // 播放狀態

// 預設卡片 UID（固定）
byte cardA[7] = {0x53, 0x17, 0xCA, 0x13, 0x13, 0x00, 0x01};
byte cardB[7] = {0x53, 0x1D, 0xCA, 0x13, 0x13, 0x00, 0x01};
byte cardC[7] = {0x53, 0x16, 0xCA, 0x13, 0x13, 0x00, 0x01};
byte cardD[7] = {0x53, 0x1E, 0xCA, 0x13, 0x13, 0x00, 0x01};
byte cardE[7] = {0x04, 0x01, 0xC3, 0xBD, 0x31, 0x02, 0x89};
```

#### 擴展後狀態（完整版 - 需實作）

```cpp
// 建議的擴展狀態結構
struct DeviceState {
  bool isConnected;           // 藍牙連線狀態
  bool isPlaying;             // 音效播放狀態
  byte currentCorrectUID[7];  // 當前正確答案 UID（由 APP 設定）
  int currentCorrectUIDSize;  // 正確答案 UID 長度
  bool waitingForScan;        // 等待 RFID 感應狀態
  int currentVolume;          // 當前音量 (0-30)
};
```

## 資料流向

### 互動題庫流程（完整版 - 需實作）

```
1. 使用者點擊「播放題目」
   ↓
2. Web App 發送指令 (JSON over Web Bluetooth API)
   {
     "command": "PLAY_QUIZ",
     "audioId": 1,
     "correctUID": "53:17:CA:13:13:00:01"
   }
   ↓
3. ESP-32 透過藍牙接收指令
   ↓
4. ESP-32 解析 JSON 指令
   - 提取 audioId → 播放題目音效 (dfplayer.play(1))
   - 提取 correctUID → 設定為 currentCorrectUID
   ↓
5. ESP-32 進入等待 RFID 感應狀態
   ↓
6. 使用者放置物件（感應到 Ntag）
   ↓
7. ESP-32 讀取 UID（rfid.PICC_ReadCardSerial()）
   ↓
8. ESP-32 播放物件音效（不論對錯）
   - 根據 UID 查找對應音效檔案
   - dfplayer.play(audioFileId)
   ↓
9. ESP-32 比對 UID
   - compareUID(scannedUID, currentCorrectUID)
   ↓
10. 若正確 → 點亮 LED 燈條（持續 3 秒）
    若錯誤 → 無動作
    ↓
11. 返回等待狀態，可接收下一個指令
```

### 當前實作流程（基礎版 - 已實作）

基於 `tap_0001.ino` 的實際流程：

```
1. 系統啟動 (setup)
   - 初始化 Serial (115200)
   - 初始化 SPI (GPIO 18, 19, 23)
   - 初始化 RFID (MFRC522, SS_PIN=5, RST_PIN=22)
   - 初始化 DFPlayer (HardwareSerial(2), GPIO 16, 17)
   - 設定音量 (15)
   ↓
2. 進入主迴圈 (loop)
   ↓
3. 檢查播放狀態
   - 若 isPlaying == true
     → 檢查 dfplayer.available()
     → 若播放完成 → 設定 isPlaying = false
     → 返回步驟 2
   ↓
4. 檢查 RFID 感應
   - rfid.PICC_IsNewCardPresent()
   - rfid.PICC_ReadCardSerial()
   ↓
5. 讀取並顯示 UID
   - 透過 Serial 輸出 UID（十六進位格式）
   ↓
6. 比對預設卡片
   - compareUID(cardA, 7) → 播放 0001.mp3
   - compareUID(cardB, 7) → 播放 0002.mp3
   - compareUID(cardC, 7) → 播放 0003.mp3
   - compareUID(cardD, 7) → 播放 0004.mp3
   - compareUID(cardE, 7) → 播放 0005.mp3
   - 未知卡片 → 僅顯示訊息
   ↓
7. 設定播放狀態
   - isPlaying = true
   ↓
8. 返回步驟 2
```

## 設計原則

### 1. Stateless 優先
- 盡量使用 Pure Functions
- 狀態集中管理
- 避免全域可變變數

### 2. 單一職責
- 每個模組/類別只負責一項功能
- 介面清晰明確

### 3. 依賴反轉
- 高層模組不依賴低層模組
- 兩者都依賴抽象

### 4. 測試友善
- 所有業務邏輯可獨立測試
- 外部依賴可模擬（Mock）

## 擴展性考量

### 未來擴展點

1. **雙向通訊**: ESP-32 → APP 回傳狀態
2. **雲端同步**: 學習記錄上傳
3. **多裝置支援**: 同時管理多個感應器
4. **進階統計**: 學習數據分析
5. **內容管理**: 動態更新題庫

### 介面設計

所有擴展功能透過介面預留擴展點：

```typescript
interface IDeviceCommunication {
  sendCommand(command: Command): Promise<void>;
  // 預留：接收回傳
  receiveResponse?(): AsyncIterable<DeviceResponse>;
}
```

### 硬體程式碼擴展指引

基於現有的 `tap_0001.ino`，擴展時需注意：

1. **保持現有功能**: 確保現有的 RFID 感應和音效播放功能不受影響
2. **模組化設計**: 將藍牙、LED 等功能獨立為函式，避免 `loop()` 過於複雜
3. **狀態管理**: 使用結構體管理狀態，避免過多全域變數
4. **錯誤處理**: 加入藍牙連線失敗、JSON 解析錯誤等處理機制
5. **向後相容**: 擴展後的程式碼應能處理無藍牙連線的情況（降級模式）

## 效能考量

### Web App 端
- Web Bluetooth API 連線管理
- React 狀態優化（useMemo, useCallback）
- 元件卸載時清理資源
- 瀏覽器相容性處理（Chrome/Edge 優先）

### 硬體端
- 低功耗模式
- 音效檔案大小優化
- RFID 掃描間隔控制

## 安全性

### 初期版本
- 本地端假性登入（0000/0000）
- 無敏感資料傳輸

### 後續版本考量
- 使用者認證機制
- 藍牙配對加密
- 資料隱私保護

