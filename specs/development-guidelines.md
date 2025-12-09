# 開發指南

## 開發原則

### 核心原則

1. **TDD 測試驅動開發**: 先寫測試，再寫實作（目標覆蓋率 80%）
2. **Stateless 設計**: 最低限度使用全域變數
3. **強型別**: 所有變數、參數、返回值必須明確型別
4. **SOLID 原則**: 遵循物件導向設計原則
5. **Clean Architecture**: 分層架構，依賴反轉

## 程式碼風格

### TypeScript/React 風格

#### 縮排與格式

```typescript
// ✓ DO: 使用 2 空格縮排
interface SoundObject {
  readonly name: string;
  readonly audioFileId: AudioFileId;
}

// ✗ DON'T: 使用 Tab 或 4 空格
interface SoundObject {
    name: string;  // 錯誤：4 空格
}
```

#### 命名規範

```typescript
// ✓ DO: camelCase for variables and functions
const audioFileId = new AudioFileId(1);
function playSound() { }

// ✓ DO: PascalCase for classes, interfaces, and types
interface SoundObject { }
class BluetoothRepository { }
type DeviceState = { ... };

// ✓ DO: SCREAMING_SNAKE_CASE for constants
const MAX_VOLUME = 30;
const DEFAULT_DEVICE_NAME = 'Relisten-001';

// ✓ DO: kebab-case for file names
sound-object.ts
bluetooth-repository.ts
play-quiz-command.ts

// ✓ DO: PascalCase for React components
function SoundCard() { }
export default SoundCard;

// ✗ DON'T: 混用命名風格
interface sound_object { }  // 錯誤：應為 PascalCase
const AudioFileId = 1;  // 錯誤：應為 camelCase
```

#### 型別註記

```typescript
// ✓ DO: 明確指定型別
const name: string = 'alarm';
const objects: SoundObject[] = [];
async function sendCommand(command: Command): Promise<boolean> { }

// ✓ DO: 使用型別推斷（當型別明確時）
const name = 'alarm';  // string 可推斷
const objects = [] as SoundObject[];  // 明確泛型

// ✗ DON'T: 使用 any（除非必要）
let result: any;  // 錯誤：避免使用 any
result = someFunction();

// ✓ DO: 使用 unknown 替代 any
function processData(data: unknown) {
  if (typeof data === 'string') {
    // 型別守衛
  }
}
```

#### 不可變性

```typescript
// ✓ DO: 優先使用 readonly 和 const
interface SoundObject {
  readonly name: string;  // 不可變欄位
  readonly audioFileId: AudioFileId;
}

// ✓ DO: 使用展開運算子進行更新
const updated = { ...original, name: 'new name' };

// ✗ DON'T: 使用可變欄位（除非必要）
interface SoundObject {
  name: string;  // 避免：可變欄位
}
```

#### 空安全

```typescript
// ✓ DO: 使用 strict null checks
let maybeNull: string | null = null;  // 可為 null
let definitelyNotNull: string = 'value';  // 不可為 null

// ✓ DO: 使用 optional chaining 和 nullish coalescing
const length = name?.length ?? 0;
const sound = sounds?.[0];

// ✓ DO: 使用型別守衛
function isString(value: unknown): value is string {
  return typeof value === 'string';
}

// ✗ DON'T: 使用非空斷言（除非確定不為 null）
const length = name!.length;  // 避免：可能拋出異常
```

### C++/Arduino 風格

#### 命名規範

```cpp
// ✓ DO: PascalCase for classes
class CommandParser { };
class BluetoothHandler { };

// ✓ DO: camelCase for functions and variables
void parseCommand();
int audioFileId = 1;

// ✓ DO: SCREAMING_SNAKE_CASE for macros and constants
#define MAX_VOLUME 30
const int DEFAULT_VOLUME = 15;

// ✓ DO: snake_case for file names
command_parser.h
bluetooth_handler.cpp
```

#### 記憶體管理

```cpp
// ✓ DO: 使用 const 和 constexpr
const int MAX_UID_SIZE = 7;
constexpr int BUFFER_SIZE = 256;

// ✓ DO: 避免動態記憶體分配（Arduino）
byte uidBuffer[7];  // Stack allocation
char jsonBuffer[256];

// ✗ DON'T: 避免使用 new/malloc（Arduino 環境）
byte* uid = new byte[7];  // 避免：記憶體碎片化
```

## 架構模式

### Clean Architecture 分層

```
┌───────────────────────────────────────┐
│      Presentation Layer (UI)         │
│  - Pages, Widgets, State Management  │
└──────────────┬────────────────────────┘
               │ depends on
┌──────────────▼────────────────────────┐
│     Application Layer (Use Cases)     │
│  - Business Logic, Services           │
└──────────────┬────────────────────────┘
               │ depends on
┌──────────────▼────────────────────────┐
│        Domain Layer (Core)            │
│  - Entities, Value Objects,           │
│    Repository Interfaces              │
└──────────────▲────────────────────────┘
               │ implements
┌──────────────┴────────────────────────┐
│   Infrastructure Layer (External)     │
│  - Bluetooth, Storage, API Clients    │
└───────────────────────────────────────┘
```

### 依賴規則

```typescript
// ✓ DO: 高層模組依賴抽象（介面）
class SendQuizCommandUseCase {
  private readonly repository: IBluetoothRepository;  // 依賴介面
  
  constructor(repository: IBluetoothRepository) {
    this.repository = repository;
  }
  
  async execute(command: PlayQuizCommand): Promise<boolean> {
    return await this.repository.sendCommand(command);
  }
}

// ✓ DO: 低層模組實作介面
class BluetoothRepositoryImpl implements IBluetoothRepository {
  private readonly manager: BluetoothManager;  // 具體實作
  
  constructor(manager: BluetoothManager) {
    this.manager = manager;
  }
  
  async sendCommand(command: Command): Promise<boolean> {
    // 實作細節
  }
}

// ✗ DON'T: 高層模組直接依賴低層模組
class SendQuizCommandUseCase {
  private readonly repository: BluetoothRepositoryImpl;  // 錯誤：依賴具體類別
}
```

### Repository 模式

```typescript
// Domain Layer: 定義介面
interface IBluetoothRepository {
  connect(device: DeviceInfo): Promise<boolean>;
  disconnect(): Promise<void>;
  sendCommand(command: Command): Promise<boolean>;
  isConnected(): boolean;
}

// Infrastructure Layer: 實作介面
class BluetoothRepositoryImpl implements IBluetoothRepository {
  private readonly manager: BluetoothManager;
  
  constructor(manager: BluetoothManager) {
    this.manager = manager;
  }
  
  async connect(device: DeviceInfo): Promise<boolean> {
    return await this.manager.connect(device.macAddress);
  }
  
  // ... 其他實作
}
```

## 錯誤處理

### 錯誤處理策略

```typescript
// ✓ DO: 使用自訂錯誤類別
class DeviceNotConnectedError extends Error {
  constructor(message = 'Device is not connected') {
    super(message);
    this.name = 'DeviceNotConnectedError';
  }
}

// ✓ DO: 在適當層級捕捉錯誤
class SendQuizCommandUseCase {
  async execute(command: PlayQuizCommand): Promise<Result<boolean>> {
    try {
      if (!this.repository.isConnected()) {
        throw new DeviceNotConnectedError();
      }
      
      const success = await this.repository.sendCommand(command);
      return Result.success(success);
      
    } catch (error) {
      if (error instanceof DeviceNotConnectedError) {
        return Result.failure(error.message);
      }
      return Result.failure(`Unknown error: ${error}`);
    }
  }
}

// ✓ DO: 使用 Result 型別封裝結果
type Result<T> = 
  | { success: true; data: T }
  | { success: false; error: string };

function success<T>(data: T): Result<T> {
  return { success: true, data };
}

function failure<T>(error: string): Result<T> {
  return { success: false, error };
}
```

### Arduino 錯誤處理

```cpp
// ✓ DO: 使用回傳碼和狀態檢查
enum CommandResult {
  SUCCESS,
  ERROR_INVALID_COMMAND,
  ERROR_INVALID_AUDIO_ID,
  ERROR_DEVICE_BUSY
};

CommandResult executeCommand(const CommandData& command) {
  if (!validateCommand(command)) {
    return ERROR_INVALID_COMMAND;
  }
  
  if (isPlaying) {
    return ERROR_DEVICE_BUSY;
  }
  
  // 執行指令
  return SUCCESS;
}

// ✓ DO: 記錄錯誤資訊
void handleError(CommandResult result) {
  switch (result) {
    case ERROR_INVALID_COMMAND:
      Serial.println("Error: Invalid command");
      break;
    case ERROR_DEVICE_BUSY:
      Serial.println("Error: Device is busy");
      break;
    default:
      break;
  }
}
```

## 狀態管理

### React 狀態管理（使用 Context API 或 Zustand）

```typescript
// ✓ DO: 使用不可變狀態
interface AppState {
  readonly connectionState: DeviceConnectionState;
  readonly currentQuizSession: QuizSession | null;
  readonly availableSounds: readonly SoundObject[];
}

// ✓ DO: 使用 React Context
interface AppContextValue {
  state: AppState;
  updateConnectionState: (state: DeviceConnectionState) => void;
  startQuizSession: (session: QuizSession) => void;
}

const AppContext = createContext<AppContextValue | null>(null);

export function AppProvider({ children }: { children: React.ReactNode }) {
  const [state, setState] = useState<AppState>({
    connectionState: DeviceConnectionState.Disconnected,
    currentQuizSession: null,
    availableSounds: [],
  });

  const updateConnectionState = useCallback((newState: DeviceConnectionState) => {
    setState((prev) => ({ ...prev, connectionState: newState }));
  }, []);

  const startQuizSession = useCallback((session: QuizSession) => {
    setState((prev) => ({ ...prev, currentQuizSession: session }));
  }, []);

  return (
    <AppContext.Provider value={{ state, updateConnectionState, startQuizSession }}>
      {children}
    </AppContext.Provider>
  );
}

// ✓ DO: 使用 Zustand（可選）
import { create } from 'zustand';

interface AppStore {
  connectionState: DeviceConnectionState;
  currentQuizSession: QuizSession | null;
  updateConnectionState: (state: DeviceConnectionState) => void;
  startQuizSession: (session: QuizSession) => void;
}

const useAppStore = create<AppStore>((set) => ({
  connectionState: DeviceConnectionState.Disconnected,
  currentQuizSession: null,
  updateConnectionState: (state) => set({ connectionState: state }),
  startQuizSession: (session) => set({ currentQuizSession: session }),
}));
```

### Arduino 狀態管理

```cpp
// ✓ DO: 使用結構體管理狀態
struct DeviceState {
  bool isConnected;
  bool isPlaying;
  byte currentCorrectUID[7];
  int currentCorrectUIDSize;
  bool waitingForScan;
  unsigned long lastActivityTime;
};

// ✓ DO: 避免全域可變變數
// 使用封裝的狀態管理類別
class StateManager {
private:
  DeviceState state;
  
public:
  StateManager() : state{false, false, {0}, 0, false, 0} {}
  
  void setConnected(bool connected) {
    state.isConnected = connected;
  }
  
  bool isConnected() const {
    return state.isConnected;
  }
  
  void setCorrectUID(const byte* uid, int size) {
    memcpy(state.currentCorrectUID, uid, size);
    state.currentCorrectUIDSize = size;
  }
  
  // ... 其他方法
};
```

## 依賴注入

### TypeScript/React 依賴注入

```typescript
// ✓ DO: 使用 Props 注入
interface InteractiveQuizPageProps {
  sendQuizCommandUseCase: SendQuizCommandUseCase;
  loadQuizItemsUseCase: LoadQuizItemsUseCase;
}

export default function InteractiveQuizPage({
  sendQuizCommandUseCase,
  loadQuizItemsUseCase,
}: InteractiveQuizPageProps) {
  // 使用注入的依賴
}

// ✓ DO: 使用 Context 進行依賴注入
interface Dependencies {
  bluetoothRepository: IBluetoothRepository;
  sendQuizCommandUseCase: SendQuizCommandUseCase;
}

const DependenciesContext = createContext<Dependencies | null>(null);

export function DependenciesProvider({ children }: { children: React.ReactNode }) {
  const bluetoothManager = useMemo(() => new BluetoothManager(), []);
  const bluetoothRepository = useMemo(
    () => new BluetoothRepositoryImpl(bluetoothManager),
    [bluetoothManager]
  );
  const sendQuizCommandUseCase = useMemo(
    () => new SendQuizCommandUseCase(bluetoothRepository),
    [bluetoothRepository]
  );

  return (
    <DependenciesContext.Provider
      value={{ bluetoothRepository, sendQuizCommandUseCase }}
    >
      {children}
    </DependenciesContext.Provider>
  );
}
```

## 非同步處理

### TypeScript Promise 和 async/await

```typescript
// ✓ DO: 使用 async/await
async function connectToDevice(device: DeviceInfo) {
  try {
    setConnectionState(DeviceConnectionState.Connecting);
    
    const success = await repository.connect(device);
    
    if (success) {
      setConnectionState(DeviceConnectionState.Connected);
    } else {
      setConnectionState(DeviceConnectionState.Error);
    }
  } catch (error) {
    console.error('Connection error:', error);
    setConnectionState(DeviceConnectionState.Error);
  }
}

// ✓ DO: 使用 React Query 或 SWR 處理非同步資料
import { useQuery } from '@tanstack/react-query';

function DeviceList() {
  const { data: devices, isLoading, error } = useQuery({
    queryKey: ['devices'],
    queryFn: () => repository.scanDevices(),
  });

  if (isLoading) return <LoadingSpinner />;
  if (error) return <ErrorMessage error={error} />;
  
  return (
    <ul>
      {devices?.map((device) => (
        <DeviceListItem key={device.deviceId} device={device} />
      ))}
    </ul>
  );
}

// ✓ DO: 使用 useEffect 清理資源
useEffect(() => {
  const subscription = repository.subscribe((event) => {
    // 處理事件
  });

  return () => {
    repository.disconnect();
    subscription.unsubscribe();
  };
}, []);
```

## 程式碼審查檢查清單

### 通用檢查

- [ ] 遵循專案規範（`./specs/` 中的定義）
- [ ] 所有測試通過
- [ ] 測試覆蓋率達到 80%
- [ ] 無 Linter 錯誤或警告
- [ ] 程式碼格式化（`dart format` 或 `clang-format`）

### 型別檢查

- [ ] 所有變數、參數、返回值都有明確型別
- [ ] 無隱式 `any` 或 `dynamic`（除非必要）
- [ ] 正確使用 null safety

### 架構檢查

- [ ] 遵循 Clean Architecture 分層
- [ ] 依賴方向正確（由外向內）
- [ ] 使用介面抽象外部依賴

### 狀態管理檢查

- [ ] 狀態不可變（使用 `final` / `const`）
- [ ] 避免全域可變變數
- [ ] 狀態更新使用 `copyWith` 或類似模式

### 效能檢查

- [ ] 避免不必要的重繪（Flutter）
- [ ] 正確釋放資源（`dispose` 方法）
- [ ] 避免記憶體洩漏

## 版本控制

### Git Commit 規範

使用 Conventional Commits 格式：

```
<type>(<scope>): <subject>

<body>

<footer>
```

**Type**:
- `feat`: 新功能
- `fix`: 修復 Bug
- `docs`: 文件更新
- `style`: 程式碼格式（不影響功能）
- `refactor`: 重構
- `test`: 測試相關
- `chore`: 其他雜項

**範例**:
```
feat(bluetooth): implement device scanning

- Add BluetoothManager.scanDevices method
- Implement device filtering by name
- Add timeout handling

Closes #123
```

```
fix(quiz): correct UID comparison logic

The UID comparison was failing for 7-byte UIDs due to
incorrect size check.

Fixes #456
```

### 分支策略

```
main (production)
  ↑
develop (development)
  ↑
feature/bluetooth-connection
feature/interactive-quiz
fix/uid-comparison-bug
```

## 工具與設定

### TypeScript 設定

```json
// tsconfig.json
{
  "compilerOptions": {
    "target": "ES2020",
    "lib": ["ES2020", "DOM", "DOM.Iterable"],
    "module": "ESNext",
    "moduleResolution": "bundler",
    "strict": true,
    "noUnusedLocals": true,
    "noUnusedParameters": true,
    "noImplicitReturns": true,
    "noFallthroughCasesInSwitch": true,
    "esModuleInterop": true,
    "skipLibCheck": true,
    "forceConsistentCasingInFileNames": true,
    "resolveJsonModule": true,
    "isolatedModules": true,
    "jsx": "preserve",
    "incremental": true,
    "plugins": [
      {
        "name": "next"
      }
    ],
    "paths": {
      "@/*": ["./*"]
    }
  },
  "include": ["next-env.d.ts", "**/*.ts", "**/*.tsx", ".next/types/**/*.ts"],
  "exclude": ["node_modules"]
}
```

### ESLint 設定

```json
// .eslintrc.json
{
  "extends": [
    "next/core-web-vitals",
    "plugin:@typescript-eslint/recommended",
    "prettier"
  ],
  "rules": {
    "@typescript-eslint/no-explicit-any": "error",
    "@typescript-eslint/explicit-function-return-type": "warn",
    "@typescript-eslint/no-unused-vars": "error"
  }
}
```

### VS Code 設定

```json
{
  "editor.formatOnSave": true,
  "editor.codeActionsOnSave": {
    "source.fixAll.eslint": true
  },
  "[typescript]": {
    "editor.tabSize": 2,
    "editor.rulers": [80]
  },
  "[typescriptreact]": {
    "editor.tabSize": 2
  }
}
```

## 效能最佳化

### React 效能

```typescript
// ✓ DO: 使用 useMemo 快取計算結果
const filteredItems = useMemo(() => {
  return items.filter(item => item.isActive);
}, [items]);

// ✓ DO: 使用 useCallback 快取函式
const handleClick = useCallback(() => {
  // 處理點擊
}, [dependencies]);

// ✓ DO: 使用 React.memo 避免不必要的重渲染
const SoundCard = React.memo(({ sound }: { sound: SoundObject }) => {
  return <div>{sound.name}</div>;
});

// ✓ DO: 避免在 render 中建立新物件
function MyComponent() {
  // ✗ DON'T
  const style = { fontSize: 16 };  // 每次 render 都建立新物件
  
  // ✓ DO
  const style = useMemo(() => ({ fontSize: 16 }), []);
  
  return <div style={style}>Hello</div>;
}
```

### Arduino 效能

```cpp
// ✓ DO: 避免在 loop() 中使用 String
// ✗ DON'T
void loop() {
  String message = "UID: " + uidToString(uid);  // 避免：記憶體碎片化
}

// ✓ DO: 使用固定大小的 buffer
void loop() {
  char buffer[32];
  snprintf(buffer, sizeof(buffer), "UID: %02X:%02X", uid[0], uid[1]);
}

// ✓ DO: 使用 F() macro 儲存字串在 Flash
Serial.println(F("Device initialized"));  // 節省 RAM
```

## 文件撰寫

### 程式碼註解

```typescript
/**
 * Sends a quiz command to the connected device.
 *
 * @param command - The command containing a valid AudioFileId and Uid
 * @returns `true` if the command was sent successfully, `false` otherwise
 * @throws {DeviceNotConnectedError} if no device is connected
 *
 * @example
 * ```typescript
 * const command = new PlayQuizCommand(
 *   new AudioFileId(1),
 *   Uid.fromHexString('53:17:CA:13:13:00:01'),
 * );
 * const success = await useCase.execute(command);
 * ```
 */
async execute(command: PlayQuizCommand): Promise<boolean> {
  // 實作
}

// ✓ DO: 使用單行註解說明複雜邏輯
// Check if the scanned UID matches the correct answer.
// We need to compare both size and all bytes.
if (scannedUid.size == correctUid.size) {
  // Compare byte by byte
  for (int i = 0; i < scannedUid.size; i++) {
    if (scannedUid.bytes[i] != correctUid.bytes[i]) {
      return false;
    }
  }
  return true;
}
```

## 除錯技巧

### TypeScript/React 除錯

```typescript
// ✓ DO: 使用 console 進行除錯（開發環境）
if (process.env.NODE_ENV === 'development') {
  console.log('Device connected:', device.name);
  console.debug('Connection state:', connectionState);
}

// ✓ DO: 使用 assert 檢查前置條件
function validateAudioId(audioId: number): asserts audioId is number {
  if (audioId < 1 || audioId > 9999) {
    throw new Error('Audio ID must be between 1 and 9999');
  }
}

// ✓ DO: 使用 React DevTools
// 安裝 Chrome 擴充功能: React Developer Tools
// 使用 Next.js DevTools: npm run dev
```

### Arduino 除錯

```cpp
// ✓ DO: 使用 Serial Monitor 除錯
#define DEBUG 1

#if DEBUG
  #define DEBUG_PRINT(x) Serial.print(x)
  #define DEBUG_PRINTLN(x) Serial.println(x)
#else
  #define DEBUG_PRINT(x)
  #define DEBUG_PRINTLN(x)
#endif

void setup() {
  #if DEBUG
    Serial.begin(115200);
    DEBUG_PRINTLN(F("Debug mode enabled"));
  #endif
}
```

## 參考資源

### TypeScript/React/Next.js
- [TypeScript Handbook](https://www.typescriptlang.org/docs/handbook/intro.html)
- [React Best Practices](https://react.dev/learn)
- [Next.js Documentation](https://nextjs.org/docs)
- [Web Bluetooth API](https://developer.mozilla.org/en-US/docs/Web/API/Web_Bluetooth_API)

### C++/Arduino
- [Arduino Style Guide](https://docs.arduino.cc/learn/contributions/arduino-library-style-guide)
- [Google C++ Style Guide](https://google.github.io/styleguide/cppguide.html)

### 設計模式
- [Design Patterns](https://refactoring.guru/design-patterns)
- [SOLID Principles](https://en.wikipedia.org/wiki/SOLID)

