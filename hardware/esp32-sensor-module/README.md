# Re:listen 感應器回饋模組 (Sensor Feedback Module)

## 🎯 專案概述

完整的 **ESP-32 基於 Arduino** 感應器回饋系統，整合：
- 🔵 **藍牙通訊** (BLE, Web Bluetooth API)
- 📱 **RFID 感應** (RC-522 模組)  
- 🔊 **音效播放** (DFPlayer Mini)
- 💡 **LED 視覺回饋** (GPIO 控制)

可透過 WebApp 遠端控制，實現互動式教學應用。

---

## 📦 專案結構

```
esp32-sensor-module/
├── src/
│   ├── tap_0001.ino           (411 行) 主程式
│   └── state.cpp              (27 行) 狀態初始化
├── include/                   6 個模組標頭檔
│   ├── state.h                (242 行) 狀態管理
│   ├── bluetooth.h            (168 行) 藍牙通訊
│   ├── rfid.h                 (147 行) RFID 感應
│   ├── audio.h                (235 行) 音效播放
│   ├── led.h                  (106 行) LED 控制
│   └── command.h              (224 行) 命令解析
├── ARCHITECTURE.md            (397 行) 系統架構
├── FLASHING_GUIDE.md          (297 行) 燒錄教學
├── platformio.ini             PlatformIO 配置
├── package.json               項目元數據
└── .gitignore
```

**總代碼**: 1,560 行 (100% 完整)

---

## 🚀 快速開始

### 1️⃣ 安裝工具

```bash
# Arduino IDE (推薦新手)
# 下載: https://www.arduino.cc/en/software

# 或使用 PlatformIO (推薦進階用戶)
# VS Code 擴展: PlatformIO IDE
```

### 2️⃣ 安裝板子和庫

根據 **FLASHING_GUIDE.md** 的 Step 2-3：
- ESP-32 Board Manager
- MFRC522 庫
- ArduinoJson 庫 (v6.21.0+)

### 3️⃣ 燒錄韌體

按照 **FLASHING_GUIDE.md** 的 11 步完整教學

### 4️⃣ 測試

使用 5 張預設卡片測試系統功能

---

## 📋 硬體需求

### 必需
- **ESP-32 DevKit** 開發板
- **USB 數據線** (Micro-USB 或 USB-C)
- **電腦** (Windows/Mac/Linux)

### 選配 (完整功能)
- **RC-522 RFID 模組**
- **DFPlayer Mini 音效模組**
- **Ntag215 RFID 卡片** (5+ 張)
- **WS2812B LED 燈條或普通 LED**
- **3W 喇叭**
- **5V 2A USB 電源供應器**

---

## 🔌 接線圖

| 硬體 | 接腳 |
|------|------|
| **RC-522 (SPI)** | CS=5, SCK=18, MOSI=23, MISO=19, RST=22 |
| **DFPlayer (UART2)** | TX=17, RX=16 |
| **LED (GPIO)** | GPIO 25 |

詳見 **ARCHITECTURE.md** 的「硬體連接」章節。

---

## 📚 文檔

### 核心文檔

1. **ARCHITECTURE.md** - 完整系統設計文檔
   - 系統架構和模組設計
   - 工作流程和狀態機制
   - 支援的 5 種指令規格
   - WebApp 整合指南

2. **FLASHING_GUIDE.md** - 燒錄教學手冊
   - Arduino IDE 完整 11 步指南
   - 驅動安裝 (Windows/Mac/Linux)
   - 常見問題排查
   - 功能測試步驟

3. **PROJECT_COMPLETION_REPORT.txt** - 完整檢查報告

---

## 🎮 支援的指令

### 1. PLAY_QUIZ - 播放題目

```json
{
  "command": "PLAY_QUIZ",
  "audioId": 1,
  "correctUID": "53:17:CA:13:13:00:01"
}
```

### 2. PLAY_SOUND - 播放聲音

```json
{
  "command": "PLAY_SOUND",
  "audioId": 3
}
```

### 3. SET_VOLUME - 調整音量

```json
{
  "command": "SET_VOLUME",
  "volume": 20
}
```

### 4. STOP_AUDIO - 停止播放

```json
{
  "command": "STOP_AUDIO"
}
```

### 5. LED_CONTROL - LED 開關

```json
{
  "command": "LED_CONTROL",
  "action": "ON",
  "duration": 3000
}
```

---

## 🧪 測試卡片

5 張預設卡片（已定義在代碼中）：

| 卡片 | UID | 音效 |
|------|-----|------|
| A | `53:17:CA:13:13:00:01` | 0001.mp3 (鬧鐘) |
| B | `53:1D:CA:13:13:00:01` | 0002.mp3 (瓦斯爐) |
| C | `53:16:CA:13:13:00:01` | 0003.mp3 |
| D | `53:1E:CA:13:13:00:01` | 0004.mp3 |
| E | `04:01:C3:BD:31:02:89` | 0005.mp3 |

---

## ⚙️ 系統特性

| 特性 | 說明 |
|------|------|
| **平台** | ESP-32 DevKit |
| **語言** | C++ (Arduino) |
| **通訊** | Bluetooth Low Energy (BLE) |
| **RFID** | SPI 介面 RC-522 |
| **音效** | UART 介面 DFPlayer Mini |
| **Flash 用量** | ~200KB (~5%) |
| **RAM 用量** | ~100KB (~24%) |
| **響應時間** | <200ms |

---

## 🔧 開發工具

- **Arduino IDE** - 標準開發環境
- **PlatformIO** - 專業級開發框架
- **VS Code** - 代碼編輯器
- **Serial Monitor** - 除錯工具

---

## 📱 WebApp 整合

使用 **Web Bluetooth API** 連接：

```javascript
// 請求藍牙裝置
const device = await navigator.bluetooth.requestDevice({
  filters: [{name: 'Relisten-001'}],
  optionalServices: ['4fafc201-1fb5-459e-8fcc-c5c9c331914b']
});

// 發送 JSON 指令
await characteristic.writeValue(
  new TextEncoder().encode(JSON.stringify(command))
);
```

詳見 **ARCHITECTURE.md** 的「與 WebApp 整合」章節。

---

## ✅ 檢查清單

### 燒錄前
- [ ] Arduino IDE 已安裝
- [ ] ESP-32 Board Manager 已安裝
- [ ] MFRC522 和 ArduinoJson 庫已安裝
- [ ] USB 驅動已安裝
- [ ] USB 線已連接

### 燒錄後
- [ ] Serial Monitor 顯示初始化訊息
- [ ] 可搜尋到 `Relisten-001` 藍牙設備
- [ ] RFID 卡片掃描正常
- [ ] 喇叭播放音效
- [ ] LED 點亮

---

## 🐛 故障排查

遇到問題？查看 **FLASHING_GUIDE.md** 的「常見問題排查」章節。

常見問題：
- ❌ 找不到 COM 埠 → 重新安裝驅動
- ❌ 編譯失敗 → 檢查庫是否安裝
- ❌ 上傳失敗 → 檢查 USB 線和 COM 埠
- ❌ 無藍牙信號 → 檢查初始化日誌

---

## 📖 詳細文檔

完整的技術文檔請參閱：
1. **ARCHITECTURE.md** - 系統設計
2. **FLASHING_GUIDE.md** - 燒錄指南

---

## 📦 版本信息

| 項目 | 內容 |
|------|------|
| **版本** | 1.0.0 |
| **狀態** | ✅ 完整完成 |
| **日期** | 2025-12-09 |
| **許可** | MIT |

---

## 🚀 下一步

1. 按照 **FLASHING_GUIDE.md** 燒錄韌體
2. 使用預設卡片進行功能測試
3. 準備 SD 卡和 MP3 音效檔案
4. 與 WebApp 進行藍牙整合測試
5. 部署到實際應用環境

---

**開發者**: [Your Name]  
**聯絡**: [Your Email]  
**Repository**: https://github.com/thetawang/bt-iot

---

Made with ❤️ for Re:listen Project
