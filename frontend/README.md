# Re:listen 感應器控制面板 (Web 應用)

## 🎯 簡介

**Re:listen 感應器控制面板**是一個基於 **Next.js 14 + React + TypeScript** 的 Web 應用，提供完整的 **Web Bluetooth API** 支援，可遠端控制 ESP-32 感應器回饋模組。

---

## ✨ 功能特性

### 核心功能
- ✓ **Web Bluetooth 連接** - 直接連接 Relisten-001 設備
- ✓ **實時狀態監控** - 顯示連接狀態和設備信息
- ✓ **5 種指令支持** - PLAY_QUIZ, PLAY_SOUND, SET_VOLUME, STOP_AUDIO, LED_CONTROL
- ✓ **互動式控制面板** - 直觀的 UI 控制各項功能
- ✓ **通訊日誌** - 實時顯示發送的指令

### 用戶界面
- 🎨 **深色主題** - 舒適的視覺體驗
- 📱 **響應式設計** - 支援桌面和平板
- ⚡ **實時反應** - 即時更新連接狀態
- 📊 **直觀展示** - 清晰的數據呈現

---

## 📋 系統需求

### 必需
- **Node.js** 18+ 或 20+
- **npm** 或 **yarn**
- **Chrome/Edge/Safari** (支援 Web Bluetooth API)
- **ESP-32 設備** (已燒錄 Relisten-001 韌體)

### 可選
- **VS Code** 開發環境
- **TypeScript** 知識

---

## 🚀 快速開始

### 1. 安裝依賴

```bash
cd /Users/thetawang/vscode/bt-iot/frontend
npm install
# 或
yarn install
```

### 2. 開發模式

```bash
npm run dev
# 輸出: ▲ Next.js 14.1.0
#       - Local:        http://localhost:3000
```

### 3. 打開瀏覽器

訪問 **http://localhost:3000**

### 4. 連接設備

1. 點擊「連接設備」按鈕
2. 在藍牙設備列表中選擇 **Relisten-001**
3. 確認連接

### 5. 發送指令

- 使用各個面板發送控制指令
- 在「通訊日誌」中查看發送記錄

---

## 🛠️ 項目結構

```
frontend/
├── src/
│   ├── app/
│   │   ├── layout.tsx         主布局
│   │   ├── page.tsx           首頁
│   │   └── globals.css        全局樣式
│   ├── components/
│   │   ├── BluetoothController.tsx  藍牙控制
│   │   ├── DeviceStatus.tsx         設備狀態
│   │   ├── CommandPanel.tsx         命令面板
│   │   └── LogViewer.tsx            日誌查看
│   └── ...
├── public/                    靜態資源
├── package.json              依賴配置
├── tsconfig.json             TypeScript 配置
├── next.config.js            Next.js 配置
├── tailwind.config.ts        Tailwind 配置
└── postcss.config.js         PostCSS 配置
```

---

## 📖 使用指南

### 連接藍牙設備

```typescript
// BluetoothController 自動處理連接
1. 點擊「連接設備」
2. 選擇 Relisten-001
3. 授予藍牙權限
```

### 發送命令

#### 播放題目 (PLAY_QUIZ)
```json
{
  "command": "PLAY_QUIZ",
  "audioId": 1,
  "correctUID": "53:17:CA:13:13:00:01"
}
```
- 播放題目音效
- 設置正確答案
- 進入掃描模式

#### 播放聲音 (PLAY_SOUND)
```json
{
  "command": "PLAY_SOUND",
  "audioId": 3
}
```
- 播放指定音效
- ID 範圍: 1-9999

#### 調整音量 (SET_VOLUME)
```json
{
  "command": "SET_VOLUME",
  "volume": 20
}
```
- 音量範圍: 0-30
- 0 = 靜音

#### 停止播放 (STOP_AUDIO)
```json
{
  "command": "STOP_AUDIO"
}
```
- 停止所有播放

#### LED 控制 (LED_CONTROL)
```json
{
  "command": "LED_CONTROL",
  "action": "ON",
  "duration": 3000
}
```
- action: "ON" 或 "OFF"
- duration: 毫秒 (0 = 持續)

---

## 🔧 開發設置

### TypeScript 支援

所有組件都使用 TypeScript 編寫，提供完整的類型檢查：

```typescript
interface CommandPanelProps {
  isConnected: boolean
}

export default function CommandPanel({ isConnected }: CommandPanelProps) {
  // 組件實現
}
```

### Tailwind CSS

使用 Tailwind CSS 的實用程式類進行樣式設計：

```tsx
<div className="bg-gray-800 border border-gray-700 rounded-lg p-6">
  <h2 className="text-xl font-bold text-blue-400">標題</h2>
</div>
```

### Web Bluetooth API

直接使用 Web Bluetooth API 進行藍牙通訊：

```typescript
const device = await navigator.bluetooth.requestDevice({
  filters: [{ name: 'Relisten-001' }],
  optionalServices: [SERVICE_UUID],
})

const characteristic = await device.gatt?.connect()
  ?.then(server => server.getPrimaryService(SERVICE_UUID))
  ?.then(service => service.getCharacteristic(CHARACTERISTIC_UUID))

await characteristic?.writeValue(data)
```

---

## 📱 UI 組件

### BluetoothController
- 管理藍牙連接/斷開
- 顯示連接狀態
- 導出命令發送函數

### DeviceStatus
- 顯示連接狀態
- 顯示設備名稱
- 即時狀態指示器

### CommandPanel
- 5 個指令發送界面
- 滑塊和輸入控制
- 最後命令顯示

### LogViewer
- 實時日誌顯示
- 最多 50 條記錄
- 清除日誌功能

---

## 🐛 故障排查

### 無法找到 Relisten-001 設備

**原因**:
- ESP-32 未開啟或藍牙未初始化
- 瀏覽器不支援 Web Bluetooth API
- 設備已與其他客戶端連接

**解決**:
1. 確認 ESP-32 已上電並運行
2. 按 Reset 按鈕重啟 ESP-32
3. 使用 Chrome/Edge (不支援 Firefox)
4. 斷開其他設備的連接

### 連接後無法發送命令

**原因**:
- 特徵值未正確初始化
- 設備已斷開連接
- 特徵值不支援寫入

**解決**:
1. 重新連接設備
2. 檢查 Serial Monitor 日誌
3. 驗證 UUID 是否正確

### 指令未被執行

**原因**:
- JSON 格式錯誤
- 參數超出範圍
- 設備忙碌中

**解決**:
1. 查看通訊日誌驗證發送的 JSON
2. 檢查參數範圍 (如音量 0-30)
3. 等待前一個操作完成

---

## 🔐 安全性

### Web Bluetooth API 安全特性
- ✓ HTTPS 加密連接
- ✓ 用戶明確授權
- ✓ 設備過濾驗證
- ✓ 安全配對機制

### 應用隱私
- ✓ 本地 JSON 解析
- ✓ 無數據上傳
- ✓ 無追蹤代碼
- ✓ 開源代碼

---

## 📈 效能最佳實踐

### 優化項目

1. **Next.js 客戶端組件**
   - 使用 `'use client'` 標記
   - 自動代碼分割

2. **狀態管理**
   - 最小化重新渲染
   - 使用 useRef 保存引用

3. **資源加載**
   - 動態導入組件
   - 自動圖片優化

---

## 🎨 主題定制

### 修改顏色

在 `tailwind.config.ts` 中：

```typescript
theme: {
  extend: {
    colors: {
      primary: '#0066cc',    // 修改主顏色
      success: '#10b981',
      warning: '#f59e0b',
      danger: '#ef4444',
    },
  },
}
```

### 修改樣式

在 `src/app/globals.css` 中：

```css
:root {
  --primary: #0066cc;
  --success: #10b981;
}
```

---

## 📦 生產構建

### 構建應用

```bash
npm run build
```

### 啟動生產服務

```bash
npm run start
```

### 部署

支援以下部署平台：
- Vercel (推薦)
- Netlify
- AWS Amplify
- 自建服務器

---

## 🔄 開發工作流程

### 開發流程

```bash
# 1. 開發模式
npm run dev

# 2. 修改代碼（Hot reload 自動更新）

# 3. 測試功能

# 4. 構建生產版本
npm run build

# 5. 本地測試生產版本
npm run start
```

### 代碼質量

```bash
# 運行 ESLint
npm run lint

# 修復格式問題
npx eslint src --fix
```

---

## 📚 相關文檔

- [Next.js 文檔](https://nextjs.org/docs)
- [React 文檔](https://react.dev)
- [Web Bluetooth API](https://developer.mozilla.org/en-US/docs/Web/API/Web_Bluetooth_API)
- [Tailwind CSS](https://tailwindcss.com/docs)

---

## 🤝 貢獻指南

歡迎提交 Issue 和 Pull Request！

---

## 📄 授權

MIT License - 開源項目

---

## 👨‍💻 開發者信息

**開發者**: [Your Name]  
**聯絡**: [Your Email]  
**Repository**: https://github.com/thetawang/bt-iot

---

**版本**: 1.0.0  
**最後更新**: 2025-12-09  
**狀態**: ✅ Ready for Development

Made with ❤️ for Re:listen Project
