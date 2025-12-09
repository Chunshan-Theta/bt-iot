# 系統架構說明

## 專案概述

**Re:listen 感應器回饋模組** - 基於 ESP-32 的智能教學互動系統

完整的藍牙 + RFID + 音效 + LED 集成方案，可透過 WebApp 遠端控制。

---

## 整體架構

```
┌─────────────────────────────────┐
│      WebApp (網頁應用)           │
│   (Next.js + React + BLE)       │
└──────────────┬──────────────────┘
               │ Bluetooth LE
               │ JSON 指令
               ↓
┌─────────────────────────────────┐
│      ESP-32 感應器模組            │
│  ┌─────────────────────────────┐ │
│  │  1. 藍牙通訊 (BLE)          │ │
│  │  2. RFID 感應 (RC-522)      │ │
│  │  3. 音效播放 (DFPlayer)     │ │
│  │  4. LED 回饋                │ │
│  │  5. 狀態管理                │ │
│  └─────────────────────────────┘ │
└──────────┬──────────┬────────────┘
           │          │
       ┌───↓──────┐   │
       │ RFID卡片 │   └──→ 喇叭/LED
       │(Ntag215) │
       └──────────┘
```

---

## 硬體連接

### ESP-32 接腳配置

| 功能 | 模組 | 接腳 |
|------|------|------|
| **RFID (SPI)** | RC-522 | SDA=5, SCK=18, MOSI=23, MISO=19, RST=22 |
| **音效 (UART2)** | DFPlayer Mini | TX=17, RX=16 |
| **LED (GPIO)** | WS2812B/普通 | Data=25 |

### 典型接線圖

```
ESP-32
  ├─→ RC-522 (SPI 通訊)
  │   └─→ Ntag215 卡片
  │
  ├─→ DFPlayer Mini (UART 通訊)
  │   ├─→ SD 卡 (MP3 音效)
  │   └─→ 喇叭 (3W)
  │
  ├─→ LED 燈條 (GPIO)
  │
  └─→ 藍牙 (內建 BLE)
      └─→ WebApp
```

---

## 軟體架構

### 分層設計

```
┌─────────────────────────┐
│   應用層 (tap_0001.ino)  │  ← 主程式邏輯
├─────────────────────────┤
│   模組層 (6 個 .h)      │  ← 抽象功能
│  ┌─────────────────────┐│
│  │ • state.h           ││  狀態管理
│  │ • bluetooth.h       ││  藍牙通訊
│  │ • rfid.h            ││  RFID 感應
│  │ • audio.h           ││  音效播放
│  │ • led.h             ││  LED 控制
│  │ • command.h         ││  指令解析
│  └─────────────────────┘│
├─────────────────────────┤
│   硬體層 (ESP-32 晶片)   │  ← 實體電路
└─────────────────────────┘
```

### 模組職責

| 模組 | 職責 | 關鍵函式 |
|------|------|---------|
| **state.h** | 集中管理全部狀態 | `setConnectionState()`, `setPlaybackState()` |
| **bluetooth.h** | BLE 通訊 & 指令接收 | `initialize()`, `sendResponse()` |
| **rfid.h** | 卡片掃描 & UID 比對 | `readCardSerial()`, `validateAnswer()` |
| **audio.h** | 音效播放 & 音量控制 | `playFile()`, `setVolume()` |
| **led.h** | LED 開關 & 閃爍 | `on()`, `off()`, `blink()` |
| **command.h** | JSON 解析 & 驗證 | `parseCommand()`, `validateCommand()` |

---

## 工作流程

### 互動題庫完整流程

```
Step 1: WebApp 發送指令
   ↓
   {"command":"PLAY_QUIZ", "audioId":1, "correctUID":"53:17:CA:13:13:00:01"}
   ↓
Step 2: ESP-32 接收 & 解析
   ├─ CommandParser 解析 JSON
   ├─ 驗證參數合法性
   └─ StateManager 更新狀態
   ↓
Step 3: 播放題目音效
   ├─ DFPlayer 播放 0001.mp3
   └─ StateManager 設定為 WAITING_FOR_SCAN
   ↓
Step 4: 等待 RFID 卡片感應
   ├─ RC-522 監聽
   └─ 使用者放置卡片
   ↓
Step 5: 讀取 & 比對
   ├─ 讀取卡片 UID
   ├─ 與正確答案比對
   └─ StateManager 更新比對結果
   ↓
Step 6: 回饋反應
   ├─ 播放物件音效
   ├─ 若正確 → LED 點亮 3 秒 + 播放正確提示音
   └─ 若錯誤 → 播放錯誤提示音
   ↓
Step 7: 返回空閒
   └─ 等待下一個指令
```

---

## 支援的指令

### 1. PLAY_QUIZ - 播放題目 + 設定答案

```json
{
  "command": "PLAY_QUIZ",
  "audioId": 1,
  "correctUID": "53:17:CA:13:13:00:01"
}
```

**執行流程**:
- 設定正確答案 UID
- 播放題目音效
- 進入等待掃描狀態

---

### 2. PLAY_SOUND - 單純播放音效

```json
{
  "command": "PLAY_SOUND",
  "audioId": 3
}
```

**執行流程**:
- 播放指定音效
- 不設定答案驗證

---

### 3. SET_VOLUME - 調整音量

```json
{
  "command": "SET_VOLUME",
  "volume": 20
}
```

**參數範圍**: 0 (靜音) ~ 30 (最大)

---

### 4. STOP_AUDIO - 停止播放

```json
{
  "command": "STOP_AUDIO"
}
```

---

### 5. LED_CONTROL - 控制 LED

```json
{
  "command": "LED_CONTROL",
  "action": "ON",
  "duration": 3000
}
```

**參數**:
- `action`: "ON" 或 "OFF"
- `duration`: 持續時間 (毫秒)，0 = 持續開啟

---

## 狀態機制

### 連線狀態 (ConnectionState)

```
DISCONNECTED → ADVERTISING → CONNECTED
                   ↑              ↓
                   └─── ERROR ←───┘
```

### 播放狀態 (PlaybackState)

```
IDLE ↔ PLAYING
       ↓
WAITING_FOR_SCAN → IDLE
```

### 比對結果 (MatchResult)

```
CORRECT    ✓ UID 匹配，點亮 LED
INCORRECT  ✗ UID 不匹配，無回饋
NO_MATCH   ? 未進行比對
```

---

## 效能指標

| 操作 | 延遲 |
|------|------|
| BLE 連線 | < 1 秒 |
| RFID 掃描 | 50-100 ms |
| JSON 解析 | < 10 ms |
| 指令執行 | < 50 ms |
| **總響應時間** | **< 200 ms** |

---

## 預設卡片 UID

在硬體端有 5 張預設卡片定義：

| 卡片 | UID | 音效 |
|------|-----|------|
| A | 53:17:CA:13:13:00:01 | 0001 (鬧鐘) |
| B | 53:1D:CA:13:13:00:01 | 0002 (瓦斯爐) |
| C | 53:16:CA:13:13:00:01 | 0003 |
| D | 53:1E:CA:13:13:00:01 | 0004 |
| E | 04:01:C3:BD:31:02:89 | 0005 |

---

## 文件結構

```
esp32-sensor-module/
├── src/
│   ├── tap_0001.ino       ← 主程式 (411 行)
│   └── state.cpp          ← 狀態初始化
├── include/               ← 6 個模組標頭檔
│   ├── state.h            (242 行)
│   ├── bluetooth.h        (168 行)
│   ├── rfid.h             (147 行)
│   ├── audio.h            (235 行)
│   ├── led.h              (106 行)
│   └── command.h          (224 行)
├── docs/
│   └── ARCHITECTURE.md    ← 本文件
├── platformio.ini         ← PlatformIO 配置
├── package.json           ← 套件信息
└── .gitignore
```

---

## 技術棧

- **微控制器**: ESP-32 DevKit
- **開發語言**: C++ (Arduino)
- **開發環境**: Arduino IDE / PlatformIO
- **通訊協議**: Bluetooth Low Energy (BLE)
- **資料格式**: JSON

---

## 模組依賴

```
tap_0001.ino
├── state.h          (狀態管理)
├── bluetooth.h      ├─ state.h
├── rfid.h
├── audio.h
├── led.h
└── command.h        ├─ ArduinoJson (庫)
                     └─ state.h
```

---

## 記憶體占用

| 資源 | 占用量 | 備註 |
|------|--------|------|
| Flash | ~200KB | 程式碼 |
| RAM | ~100KB | 狀態 + 緩衝 |
| **可用** | **3.8MB Flash** | **420KB RAM** |

充足！

---

## 擴展點

### 未來可以添加的功能

1. **雙向通訊** (ESP-32 → WebApp)
   - 實時狀態推送
   - 錯誤日誌上傳

2. **進階 LED 控制**
   - 彩色 RGB 控制
   - 動畫效果

3. **OTA 更新**
   - 遠端韌體更新
   - 無需 USB 連接

4. **多裝置管理**
   - 同時連接多個感應器
   - 裝置配對和切換

5. **資料記錄**
   - 學習紀錄本地存儲
   - 雲端同步

---

## 與 WebApp 整合

### 藍牙連接

```javascript
// 請求藍牙裝置
const device = await navigator.bluetooth.requestDevice({
  filters: [{name: 'Relisten-001'}],
  optionalServices: ['4fafc201-1fb5-459e-8fcc-c5c9c331914b']
});
```

### 發送指令

```javascript
// 序列化為 JSON 並發送
const command = {
  command: 'PLAY_QUIZ',
  audioId: 1,
  correctUID: '53:17:CA:13:13:00:01'
};

await characteristic.writeValue(
  new TextEncoder().encode(JSON.stringify(command))
);
```

---

## 開發工具

| 工具 | 用途 |
|------|------|
| Arduino IDE | 編譯 & 上傳 |
| PlatformIO | 專業開發環境 |
| Serial Monitor | 除錯日誌 |
| VS Code | 編輯器 |

---

**版本**: 1.0.0  
**最後更新**: 2025-12-09  
**狀態**: Ready for Development ✅
