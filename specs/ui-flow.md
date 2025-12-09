# UI 流程規範

## 頁面結構

### 路由架構（Next.js App Router）

```
/                          # 登入頁面
├── /home                  # 板塊選擇
├── /self-learning         # 自主學習
├── /learning-practice     # 學習練習
├── /interactive-quiz      # 互動題庫（核心功能）
├── /sound-learning        # 物件音效學習
└── /audio-player          # 音效播放
```

## 頁面流程

### 1. 登入頁面 (`/`)

**功能**:
- 假性登入（帳號/密碼：0000/0000）
- 驗證後跳轉至板塊選擇頁面

**UI 元素**:
- 帳號輸入框
- 密碼輸入框
- 登入按鈕

**狀態管理**:
```typescript
interface LoginState {
  username: string;
  password: string;
  isLoading: boolean;
  error: string | null;
}
```

**流程**:
```
使用者輸入 → 點擊登入 → 驗證（0000/0000） → 成功 → 跳轉 /home
                                      ↓
                                    失敗 → 顯示錯誤訊息
```

### 2. 板塊選擇頁面 (`/home`)

**功能**:
- 顯示所有功能板塊
- 導航至各功能頁面

**UI 元素**:
- 自主學習按鈕（連結至 `/self-learning`）
- 學習練習按鈕（連結至 `/learning-practice`）
- 互動題庫按鈕（連結至 `/interactive-quiz`）
- 物件音效學習按鈕（連結至 `/sound-learning`）
- 音效播放按鈕（連結至 `/audio-player`）
- 線上教學按鈕（第一版不連結，僅顯示）
- 教具擴增按鈕（第一版不連結，僅顯示）

**設計**:
- 網格或卡片式佈局
- 每個板塊顯示圖示和名稱
- 點擊後導航至對應頁面

### 3. 自主學習頁面 (`/self-learning`)

**功能**:
- 提供自主學習環境
- 可選擇不同學習主題

**UI 元素**:
- 返回按鈕（返回 `/home`）
- 學習主題列表
- 開始學習按鈕

**狀態管理**:
```typescript
interface SelfLearningState {
  selectedTopic: string | null;
  isLearning: boolean;
}
```

### 4. 學習練習頁面 (`/learning-practice`)

**功能**:
- 練習模式
- 迴轉鍵返回自主學習頁面

**UI 元素**:
- 迴轉鍵（返回 `/self-learning`）
- 練習內容區域
- 進度顯示

**狀態管理**:
```typescript
interface LearningPracticeState {
  currentStep: number;
  totalSteps: number;
  progress: number;
}
```

### 5. 互動題庫頁面 (`/interactive-quiz`) ⭐ 核心功能

**功能**:
- 顯示題庫列表
- 播放題目音效
- 發送指令至 ESP-32
- 等待使用者放置物件
- 顯示結果

**UI 元素**:
- 返回按鈕
- 藍牙連線狀態指示器
- 題庫列表
- 每個題目包含：
  - 題目編號
  - 播放按鈕
  - 狀態指示（未開始/進行中/已完成）

**狀態管理**:
```typescript
interface InteractiveQuizState {
  connectionState: DeviceConnectionState;
  quizItems: QuizItem[];
  currentQuizId: string | null;
  isPlaying: boolean;
  waitingForAnswer: boolean;
}
```

**核心流程**:

```
1. 使用者點擊「播放題目 1」
   ↓
2. 檢查藍牙連線狀態
   - 未連線 → 顯示連線提示
   - 已連線 → 繼續
   ↓
3. 發送 PLAY_QUIZ 指令
   {
     "command": "PLAY_QUIZ",
     "audioId": 1,
     "correctUID": "53:17:CA:13:13:00:01"
   }
   ↓
4. 顯示「等待答案」狀態
   ↓
5. （硬體端處理 RFID 感應）
   ↓
6. 更新題目狀態
   - 正確 → 顯示 ✓
   - 錯誤 → 顯示 ✗
```

**UI 互動**:

```typescript
// 題目卡片元件
interface QuizItemCardProps {
  quizItem: QuizItem;
  onPlay: (quizItem: QuizItem) => void;
  status: 'idle' | 'playing' | 'waiting' | 'correct' | 'wrong';
}

// 使用範例
<QuizItemCard
  quizItem={quizItem}
  onPlay={handlePlayQuiz}
  status={getQuizStatus(quizItem.id)}
/>
```

### 6. 物件音效學習頁面 (`/sound-learning`)

**功能**:
- 顯示所有聲音物件
- 點擊播放物件音效
- 學習物件與音效的對應關係

**UI 元素**:
- 返回按鈕
- 聲音物件卡片列表
- 每個卡片包含：
  - 物件名稱
  - 物件圖片（如有）
  - 播放按鈕

**狀態管理**:
```typescript
interface SoundLearningState {
  soundObjects: SoundObject[];
  currentlyPlaying: string | null;
}
```

### 7. 音效播放頁面 (`/audio-player`)

**功能**:
- 純音效播放介面
- 可選擇不同音效檔案

**UI 元素**:
- 返回按鈕
- 音效列表
- 播放控制（播放/暫停/停止）
- 音量控制

**狀態管理**:
```typescript
interface AudioPlayerState {
  currentAudioId: number | null;
  isPlaying: boolean;
  volume: number;
}
```

## 共用元件

### 1. 藍牙連線狀態指示器

```typescript
interface ConnectionStatusProps {
  state: DeviceConnectionState;
  onConnect?: () => void;
  onDisconnect?: () => void;
}

// 顯示狀態：
// - 未連線：紅色指示燈 + 「未連線」文字 + 連線按鈕
// - 連線中：黃色指示燈 + 「連線中...」文字
// - 已連線：綠色指示燈 + 「已連線」文字 + 斷線按鈕
```

### 2. 導航按鈕

```typescript
interface NavigationButtonProps {
  label: string;
  href: string;
  icon?: React.ReactNode;
  variant?: 'primary' | 'secondary';
}
```

### 3. 載入狀態

```typescript
interface LoadingSpinnerProps {
  size?: 'small' | 'medium' | 'large';
  message?: string;
}
```

## 狀態管理策略

### 使用 React Context + Hooks

```typescript
// contexts/AppContext.tsx
interface AppContextValue {
  connectionState: DeviceConnectionState;
  currentUser: User | null;
  quizSession: QuizSession | null;
  connectDevice: (device: DeviceInfo) => Promise<void>;
  disconnectDevice: () => Promise<void>;
  sendQuizCommand: (command: PlayQuizCommand) => Promise<void>;
}

// 使用方式
const { connectionState, sendQuizCommand } = useAppContext();
```

### 使用 Zustand（可選）

```typescript
// stores/app-store.ts
interface AppStore {
  connectionState: DeviceConnectionState;
  currentUser: User | null;
  connectDevice: (device: DeviceInfo) => Promise<void>;
  disconnectDevice: () => Promise<void>;
}

const useAppStore = create<AppStore>((set) => ({
  connectionState: DeviceConnectionState.Disconnected,
  currentUser: null,
  connectDevice: async (device) => {
    // 實作
  },
  disconnectDevice: async () => {
    // 實作
  },
}));
```

## 響應式設計

### 斷點定義

```typescript
const breakpoints = {
  mobile: '640px',
  tablet: '768px',
  desktop: '1024px',
  wide: '1280px',
};
```

### 佈局策略

- **手機**: 單欄佈局，卡片堆疊
- **平板**: 兩欄佈局
- **桌面**: 三欄或網格佈局

## 錯誤處理 UI

### 錯誤訊息顯示

```typescript
interface ErrorMessageProps {
  error: string;
  onDismiss?: () => void;
}

// 顯示位置：
// - Toast 通知（非阻塞）
// - Inline 錯誤訊息（表單驗證）
// - 全頁錯誤頁面（嚴重錯誤）
```

### 錯誤類型

1. **藍牙連線錯誤**
   - 裝置未找到
   - 連線失敗
   - 連線中斷

2. **指令發送錯誤**
   - 裝置未連線
   - 指令格式錯誤
   - 發送失敗

3. **驗證錯誤**
   - 登入驗證失敗
   - 輸入格式錯誤

## 無障礙設計 (A11y)

### 基本要求

- 所有互動元素可透過鍵盤操作
- 提供適當的 ARIA 標籤
- 顏色對比度符合 WCAG AA 標準
- 支援螢幕閱讀器

### 實作範例

```typescript
<button
  onClick={handlePlay}
  aria-label="播放題目 1 音效"
  aria-pressed={isPlaying}
>
  <PlayIcon />
  <span className="sr-only">播放</span>
</button>
```

## 動畫與過渡效果

### 使用 Framer Motion（可選）

```typescript
import { motion } from 'framer-motion';

<motion.div
  initial={{ opacity: 0, y: 20 }}
  animate={{ opacity: 1, y: 0 }}
  exit={{ opacity: 0, y: -20 }}
  transition={{ duration: 0.3 }}
>
  {/* 內容 */}
</motion.div>
```

### 過渡場景

- 頁面切換：淡入淡出
- 狀態變更：平滑過渡
- 載入狀態：骨架屏（Skeleton）

## 效能優化

### 程式碼分割

```typescript
// 動態載入頁面元件
const InteractiveQuizPage = dynamic(
  () => import('@/app/(main)/interactive-quiz/page'),
  { ssr: false } // 需要 Web Bluetooth API，不進行 SSR
);
```

### 圖片優化

```typescript
import Image from 'next/image';

<Image
  src="/images/sound-object.jpg"
  alt="聲音物件"
  width={200}
  height={200}
  loading="lazy"
/>
```

## 瀏覽器相容性

### Web Bluetooth API 支援

- ✅ Chrome 56+
- ✅ Edge 79+
- ❌ Firefox（不支援）
- ❌ Safari（不支援）

### 降級處理

```typescript
if (!navigator.bluetooth) {
  return (
    <div>
      <p>您的瀏覽器不支援 Web Bluetooth API</p>
      <p>請使用 Chrome 或 Edge 瀏覽器</p>
    </div>
  );
}
```

## 測試考量

### 元件測試

```typescript
// __tests__/components/QuizItemCard.test.tsx
describe('QuizItemCard', () => {
  it('should call onPlay when play button is clicked', () => {
    const mockOnPlay = jest.fn();
    render(<QuizItemCard onPlay={mockOnPlay} />);
    // 測試邏輯
  });
});
```

### E2E 測試

```typescript
// e2e/interactive-quiz.spec.ts
test('should send quiz command when play button clicked', async () => {
  // 測試完整流程
});
```

