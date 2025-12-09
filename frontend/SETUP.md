# 前端應用開發設置

## 環境變數

創建 `.env.local` 文件（本地開發）：

```env
# 開發伺服器
NEXT_PUBLIC_API_URL=http://localhost:3000
```

## API 配置

Web Bluetooth API 使用以下 UUID:

```
Service UUID:        4fafc201-1fb5-459e-8fcc-c5c9c331914b
Characteristic UUID: beb5483e-36e1-4688-b7f5-ea07361b26a8
Device Name:         Relisten-001
```

## 瀏覽器支援

| 瀏覽器 | 版本 | 支援狀態 |
|-------|------|--------|
| Chrome | 56+ | ✅ 完全支援 |
| Edge | 79+ | ✅ 完全支援 |
| Opera | 43+ | ✅ 完全支援 |
| Safari | 14.1+ | ⚠️ 有限支援 |
| Firefox | - | ❌ 不支援 |

## 開發提示

### 調試 Bluetooth

打開 Chrome DevTools (F12):
1. 進入 Console 標籤
2. 執行 `window.sendBluetoothCommand({command: 'PLAY_SOUND', audioId: 1})`

### 查看網路流量

1. 打開 DevTools → Network
2. 檢查 WebSocket 連接
3. 監控藍牙命令發送

### 效能監控

1. 使用 Chrome DevTools → Performance
2. 記錄應用操作
3. 分析性能瓶頸

## 常見問題

### Q: 為什麼沒有看到 Relisten-001?
A: 確保 ESP-32 已開啟且運行藍牙服務

### Q: 為什麼無法連接?
A: 嘗試重啟 ESP-32，檢查 USB 驅動

### Q: 指令發送後沒有反應?
A: 檢查通訊日誌，驗證命令格式

## 技術棧詳情

### Next.js 14
- App Router (不是 Pages Router)
- 伺服器和客戶端組件混合
- 自動代碼分割和優化

### React 18
- Hooks API (useState, useEffect, useRef)
- 函數式組件
- 自動批量更新

### TypeScript
- 完整的類型檢查
- 介面定義
- 泛型支援

### Tailwind CSS v3
- 實用程式優先
- 響應式設計
- 深色模式支援

## 部署檢查清單

- [ ] 所有環境變數已設置
- [ ] TypeScript 檢查通過
- [ ] ESLint 檢查通過
- [ ] 構建無錯誤
- [ ] 本地測試成功
- [ ] 生產構建檢查

## 性能指標

目標 Lighthouse 分數:
- Performance: > 90
- Accessibility: > 95
- Best Practices: > 95
- SEO: > 95

## 監控和分析

建議添加:
- Google Analytics (分析用戶行為)
- Sentry (錯誤跟蹤)
- Web Vitals (效能監控)

## 更新日誌

### v1.0.0 (2025-12-09)
- ✅ 初始發布
- ✅ 5 種指令支持
- ✅ Web Bluetooth 連接
- ✅ 實時狀態監控
- ✅ 通訊日誌記錄
