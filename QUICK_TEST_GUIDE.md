# 快速功能測試指南

## 🎯 功能: 前端按鈕點擊更新硬體目標標籤

---

## ⚡ 快速開始 (5分鐘)

### Step 1: 硬體準備 (1分鐘)
```bash
# 確保 ESP-32 已燒錄韌體並通電
# 打開 Arduino IDE Serial Monitor (波特率: 115200)
# 應看到初始化訊息:
# [SYSTEM] Initializing...
# [BLE] Starting BLE Server
# [BLUETOOTH] Device name: Relisten-001
```

### Step 2: 前端啟動 (1分鐘)
```bash
cd /Users/thetawang/vscode/bt-iot/frontend
npm install    # 如還未安裝
npm run dev
# 訪問 http://localhost:3000
```

### Step 3: 藍牙連接 (1分鐘)
```
1. 打開前端頁面 (http://localhost:3000)
2. 左上角「藍牙控制」區域
3. 點擊「連接設備」按鈕
4. 選擇 Relisten-001
5. 確認連接成功 (綠色 ✓ 顯示)
```

### Step 4: 執行核心功能測試 (2分鐘)
```
1. 在「控制面板」找到「播放題目 (PLAY_QUIZ)」區域
2. 輸入目標標籤 UID (例: 53:17:CA:13:13:00:01)
3. 點擊「播放題目」按鈕
4. 查看 Serial Monitor 輸出:
   
   ✅ 預期輸出:
   [CMD] PLAY_QUIZ
         Audio ID: 1
         Correct UID: 53:17:CA:13:13:00:01
   [CMD] Ready to scan RFID card
   
5. 用 RFID 卡片掃描
   ✅ 正確答案: 播放正確音效 + LED 綠色亮
   ❌ 錯誤答案: 播放錯誤音效 + LED 紅色亮
```

---

## 📋 逐步測試 (詳細版)

### 前置條件
- [ ] ESP-32 已燒錄 `tap_0001.ino`
- [ ] USB 線連接到電腦
- [ ] 準備至少 2 張 RFID 卡片
- [ ] 瀏覽器支持 Web Bluetooth (Chrome/Edge/Opera)

### 測試流程

#### Phase 1: 連接驗證
```
□ 打開 Serial Monitor，確認設備在線
  預期: [BLE] BLE Server started
  
□ 前端頁面打開
  位置: http://localhost:3000
  
□ 連接設備
  按鈕: 「連接設備」
  預期: 綠色 ✓ 和 "設備已連接"
```

#### Phase 2: 命令發送驗證
```
□ 選擇 PLAY_QUIZ 面板
  位置: 控制面板左側，綠色區域
  
□ 修改 UID 輸入框
  當前值: 53:17:CA:13:13:00:01
  改為: [掃描實際卡片 UID]
  
□ 點擊「播放題目」按鈕
  預期: 按鈕變灰，顯示「發送中...」
  
□ 檢查 Serial Monitor
  應顯示:
  [CMD] PLAY_QUIZ
        Audio ID: 1
        Correct UID: XX:XX:XX:XX:XX:XX:XX
```

#### Phase 3: 狀態更新驗證
```
□ 掃描目標卡片 (UID 與設置相同)
  預期:
  [RFID] Card detected!
         UID: XX:XX:XX:XX:XX:XX:XX
  [RFID] CORRECT ANSWER!
  [AUDIO] Playing correct sound
  [LED] Green light ON
  
□ 掃描非目標卡片
  預期:
  [RFID] Card detected!
         UID: YY:YY:YY:YY:YY:YY:YY
  [RFID] WRONG ANSWER!
  [AUDIO] Playing error sound
  [LED] Red light ON
```

#### Phase 4: 重複測試驗證
```
□ 修改 UID 為另一張卡片的 UID
  動作: 更新輸入框，點擊「播放題目」
  
□ 掃描新的目標卡片
  預期: 播放正確音效，LED 綠色
  
□ 掃描舊的目標卡片
  預期: 播放錯誤音效，LED 紅色
  
□ 驗證狀態正確更新
  表明: 目標標籤確實被更新了
```

---

## 📊 測試結果記錄表

| 測試項目 | 預期結果 | 實際結果 | 狀態 |
|---------|---------|---------|------|
| 設備連接 | 綠色 ✓ | | ☐ |
| 命令解析 | Serial 顯示 PLAY_QUIZ | | ☐ |
| UID 接收 | Serial 顯示正確的 UID | | ☐ |
| 狀態更新 | WAITING_FOR_SCAN | | ☐ |
| 正確答案 | 播放正確音效 + 綠燈 | | ☐ |
| 錯誤答案 | 播放錯誤音效 + 紅燈 | | ☐ |
| 重複測試 | 第 2 次 UID 更新成功 | | ☐ |
| 日誌記錄 | 前端日誌查看器顯示命令 | | ☐ |

---

## 🔧 常見問題排查

### 問題 1: 設備連接失敗
```
症狀: 點擊「連接設備」無反應
解決:
  1. 確認 ESP-32 已上電並運行
  2. 檢查 Serial Monitor 是否顯示 BLE 初始化
  3. 確認瀏覽器支持 Web Bluetooth (Chrome/Edge/Opera)
  4. 嘗試重新載入頁面並重新連接
```

### 問題 2: 命令發送失敗
```
症狀: 點擊「播放題目」後沒有 Serial 輸出
解決:
  1. 確認設備已連接 (綠色 ✓)
  2. 驗證 UID 格式正確 (HEX:HEX:...)
  3. 檢查前端日誌 (F12 開發者工具)
  4. 檢查 Serial Monitor 是否有錯誤訊息
```

### 問題 3: 掃描未檢測到卡片
```
症狀: 掃描卡片後沒有反應
解決:
  1. 確認 RFID 讀卡機 SDA 接在 GPIO 5
  2. 確認 RFID 天線正面朝上
  3. 嘗試多次掃描同一卡片
  4. 檢查 RFID 卡片是否正常工作
```

### 問題 4: 音效未播放
```
症狀: 掃描後沒有聲音
解決:
  1. 確認 DFPlayer Mini 已連接
  2. 確認 SD 卡中有 MP3 文件 (0001.mp3 等)
  3. 檢查音量設置 (0-30 範圍)
  4. 查看 Serial Monitor 中音效播放日誌
```

---

## 💡 深度驗證 (可選)

### Web Bluetooth API 驗證
```javascript
// 在前端控制台 (F12) 執行:
console.log(navigator.bluetooth)  // 應返回藍牙 API 物件

// 檢查已連接設備
navigator.bluetooth.getAvailability().then(available => {
  console.log('Bluetooth available:', available)
})
```

### Serial Monitor 進階檢查
```
期望的完整日誌序列:

[SYSTEM] Initializing...
[STATE] State initialized
[RFID] RFID reader initialized
[AUDIO] DFPlayer Mini initialized
[LED] LED pin initialized
[BLE] Starting BLE Server
[BLUETOOTH] Service UUID: 4fafc201-1fb5-459e-8fcc-c5c9c331914b
[BLUETOOTH] Characteristic UUID: beb5483e-36e1-4688-b7f5-ea07361b26a8
[BLUETOOTH] Device name: Relisten-001
[BLE] BLE Server started

[BLE] Client connected
[CMD] PLAY_QUIZ
      Audio ID: 1
      Correct UID: 53:17:CA:13:13:00:01
[AUDIO] Playing file: 0001.mp3
[CMD] Ready to scan RFID card

[RFID] Card detected!
       UID: 53:17:CA:13:13:00:01
[RFID] CORRECT ANSWER!
[AUDIO] Playing correct sound
[LED] Green light ON (5 seconds)
```

---

## ✅ 驗收標準

功能實現完整當且僅當：

1. ✅ **前端輸入**: 用戶可在 UI 輸入目標標籤 UID
2. ✅ **按鈕點擊**: 點擊「播放題目」按鈕發送命令
3. ✅ **命令傳輸**: Web Bluetooth 成功傳輸 JSON 命令
4. ✅ **硬體接收**: ESP-32 Serial Monitor 顯示接收到的 UID
5. ✅ **狀態更新**: 硬體內部狀態確實更新為新的目標 UID
6. ✅ **功能驗證**: 掃描卡片時，正確答案與目標 UID 比對成功
7. ✅ **反饋確認**: 根據比對結果播放正確/錯誤音效

---

## 📞 支援資源

- **硬體文檔**: `/hardware/esp32-sensor-module/ARCHITECTURE.md`
- **硬體燒錄**: `/hardware/esp32-sensor-module/FLASHING_GUIDE.md`
- **前端文檔**: `/frontend/README.md`
- **前端設置**: `/frontend/SETUP.md`
- **功能驗證**: `/FEATURE_VERIFICATION.md`

---

**測試日期**: ___________  
**測試人員**: ___________  
**最終驗收**: ☐ 通過  ☐ 未通過  

---

Made with ❤️ for Re:listen Project
