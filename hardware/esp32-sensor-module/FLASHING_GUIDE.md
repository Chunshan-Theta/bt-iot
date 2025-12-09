# 燒錄教學手冊

## 快速開始 (5 分鐘)

### 1. 準備工作

**必需物品**:
- ✅ ESP-32 DevKit
- ✅ USB 數據線
- ✅ 電腦 (Windows/Mac/Linux)

**選配硬體** (測試用):
- RC-522 RFID 模組
- DFPlayer Mini + SD 卡
- Ntag215 卡片
- LED 燈條
- 喇叭

---

## 方法：使用 Arduino IDE（推薦新手）

### Step 1: 安裝 Arduino IDE

1. 下載 [Arduino IDE](https://www.arduino.cc/en/software)
2. 安裝到電腦

### Step 2: 安裝 ESP-32 板子

1. 打開 Arduino IDE

2. 進入 `File` → `Preferences`

3. 在 "Additional Board Manager URLs" 欄位中加入：
   ```
   https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json
   ```

4. 點擊 `OK`

5. 進入 `Tools` → `Board` → `Boards Manager`

6. 搜尋 `esp32`

7. 點擊 "esp32 by Espressif Systems"，選擇最新版本，點擊 `Install`

   等待安裝完成...

### Step 3: 安裝必需的庫

1. 進入 `Sketch` → `Include Library` → `Manage Libraries`

2. 搜尋 `MFRC522`，by GithubCommunity，點擊 `Install`

3. 搜尋 `ArduinoJson`，by Benoit Blanchon，版本 **6.21.0 或以上**，點擊 `Install`

### Step 4: 安裝驅動程式

#### Windows
1. 下載 [CH340 驅動](https://www.wch.cn/downloads/CH341SER_EXE.html)
2. 執行安裝程式
3. 重啟電腦

#### Mac
```bash
brew tap wch-ch/ch340 https://github.com/WCHSoftware/ch340t_macos.git
brew install ch340t_macos
```

#### Linux
通常預裝，無需額外操作

### Step 5: 連接 ESP-32

1. 用 USB 線連接 ESP-32 到電腦
2. 進入 `Tools` → `Port`
3. 選擇 **COM3**、**COM4** 或 **/dev/cu.usbserial-...**

   > 如果看不到 COM 埠，表示驅動未安裝或 USB 線不是數據線

### Step 6: 選擇開發板

1. `Tools` → `Board` → 搜尋 `ESP32`
2. 選擇 **ESP32 Dev Module**

### Step 7: 配置上傳設定

```
Tools → 
├── Board: ESP32 Dev Module
├── Flash Mode: DIO
├── Flash Size: 4MB
├── Flash Frequency: 80MHz
├── CPU Frequency: 80MHz (節省) 或 240MHz (快速)
├── Upload Speed: 115200
└── Port: COM3 (或你的埠號)
```

### Step 8: 打開程式碼

1. `File` → `Open`

2. 找到並打開：
   ```
   hardware/esp32-sensor-module/src/tap_0001.ino
   ```

3. Arduino IDE 會問是否在同個資料夾建立子資料夾
   - 點擊 `Yes` (這樣會自動找到 include/ 資料夾)

### Step 9: 驗證編譯

1. 點擊 ✓ **Verify** 按鈕 (或 Ctrl+R)

2. 等待編譯完成

   期望看到：
   ```
   Compiling sketch...
   Sketch uses 411234 bytes (31%) of program storage space...
   Maximum is 1310720 bytes.
   
   Sketch uses 98765 bytes (23%) of dynamic memory...
   ```

   如果看到錯誤，檢查：
   - ❌ 庫未安裝？ → 重新安裝 MFRC522 & ArduinoJson
   - ❌ 語法錯誤？ → 檢查 include/ 資料夾是否在同位置

### Step 10: 上傳程式

1. 點擊 ➡️ **Upload** 按鈕 (或 Ctrl+U)

2. 等待上傳
   ```
   Uploading...
   [============================] 100%
   ```

   成功提示：
   ```
   Leaving... Hard resetting via RTS pin...
   ```

### Step 11: 監視序列埠

1. 點擊 🔍 **Serial Monitor** 按鈕 (或 Ctrl+Shift+M)

2. **重要**: 確認波特率設為 **115200**

3. 按 ESP-32 上的 **Reset 按鈕**

4. 應該看到初始化訊息：
   ```
   ========================================
   Re:listen Sensor Feedback Module
   ESP-32 Initialization
   ========================================
   
   [RFID] Initialized successfully
   [AUDIO] Initialized successfully
   [LED] Initialized successfully
   [BLE] Initialized successfully
   [BLE] Device name: Relisten-001
   
   [SYSTEM] System ready!
   ```

✅ **成功！** 燒錄完成

---

## 常見問題排查

### ❌ 問題：找不到 COM 埠

**原因**:
- USB 驅動未安裝
- USB 線不是數據線
- ESP-32 未開啟

**解決**:
1. 下載並安裝 [CH340 驅動](https://www.wch.cn/downloads/CH341SER_EXE.html)
2. 更換 USB 線試試
3. 檢查 ESP-32 上的 LED 是否亮
4. 重新插拔 USB

### ❌ 問題：編譯失敗

**常見錯誤**:
```
fatal error: MFRC522.h: No such file or directory
```

**原因**: MFRC522 庫未安裝

**解決**:
```
Sketch → Include Library → Manage Libraries
搜尋 "MFRC522" by GithubCommunity
點擊 Install
```

### ❌ 問題：上傳失敗

**錯誤訊息**:
```
A fatal error occurred: Failed to connect to ESP32
```

**原因**: USB 驅動或 COM 埠設定有誤

**解決**:
1. Tools → Port → 選擇正確的 COM 埠
2. 按 ESP-32 上的 **Boot** 按鈕保持 (等待 upload)
3. 或在 Arduino IDE 中設定：
   - Tools → Upload Speed → 115200
   - Tools → Flash Mode → DIO

### ❌ 問題：序列埠無訊息

**原因**: 波特率設定錯誤

**解決**:
1. 確認右下角波特率是 **115200**
2. 按 Reset 按鈕

---

## 測試步驟

### 1️⃣ 序列埠測試

打開序列埠監視器，應看到：

```
[SYSTEM] System ready!
[SYSTEM] Waiting for Bluetooth connection and commands...
```

### 2️⃣ RFID 測試

1. 準備 Ntag215 卡片

2. 將卡片放在 RC-522 上方

3. 序列埠應顯示：
   ```
   [RFID] Card detected
   [RFID] UID: 53:17:CA:13:13:00:01
   ```

### 3️⃣ 音效測試

在序列埠發送命令（使用序列埠監視器頂部的輸入框）：

```json
{"command":"PLAY_SOUND","audioId":1}
```

應該聽到喇叭播放音效

### 4️⃣ 藍牙測試

1. 用手機或電腦搜尋藍牙

2. 找到並連接 `Relisten-001`

3. 序列埠應顯示：
   ```
   [BLE] Client connected
   ```

### 5️⃣ 完整流程測試

發送指令：
```json
{
  "command": "PLAY_QUIZ",
  "audioId": 1,
  "correctUID": "53:17:CA:13:13:00:01"
}
```

**期望動作**:
1. ✓ 播放題目音效 (0001.mp3)
2. ✓ 進入等待掃描狀態
3. ✓ 放置卡片 A (53:17:CA:13:13:00:01)
4. ✓ LED 點亮 3 秒
5. ✓ 播放物件音效
6. ✓ 播放正確提示音

---

**版本**: 1.0.0  
**最後更新**: 2025-12-09  
**難度**: ⭐⭐ (初級)
