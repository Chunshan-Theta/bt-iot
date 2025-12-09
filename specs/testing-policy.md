# 測試政策與規範

## 測試原則

### 核心原則

1. **TDD 測試驅動開發**: 所有功能必須先寫測試，再實作
2. **測試覆蓋率**: 目標達成 80% 以上
3. **自動化優先**: 所有測試必須可自動執行
4. **快速回饋**: 單元測試執行時間應 < 5 秒
5. **隔離性**: 測試之間互不影響，可並行執行

### Bug 修復流程

**強制執行 TDD 流程**:

1. **重現 Bug**: 撰寫失敗的測試來重現 Bug
2. **修復程式碼**: 實作修復邏輯
3. **驗證測試**: 確保測試通過
4. **回歸測試**: 執行完整測試套件

## 測試分類

### 1. 單元測試 (Unit Tests)

**目標**: 測試單一函式、方法或類別

**覆蓋範圍**:
- 所有業務邏輯函式
- 值物件 (Value Objects)
- 資料模型轉換
- 指令序列化/反序列化

**工具與框架**:
- **TypeScript/React**: Jest 或 Vitest
- **C++/Arduino**: 手動測試框架或 Google Test

**執行方式**:
```bash
# Jest
npm test

# Vitest
npm run test

# 或針對特定檔案
npm test sound-object.test.ts
```

### 2. 整合測試 (Integration Tests)

**目標**: 測試多個模組之間的互動

**覆蓋範圍**:
- 藍牙通訊流程
- Repository 與 Service 互動
- 完整的 Use Case 流程

**工具與框架**:
- **Next.js/React**: Jest 或 Vitest（整合測試）
- **硬體**: 實機測試

**執行方式**:
```bash
# Jest Integration Tests
npm test -- integration

# Vitest Integration Tests
npm run test:integration
```

### 3. 元件測試 (Component Tests)

**目標**: 測試 React 元件的渲染與互動

**覆蓋範圍**:
- 所有自訂 React 元件
- 頁面導航邏輯
- 使用者互動行為

**工具與框架**:
- **React**: React Testing Library + Jest/Vitest

**執行方式**:
```bash
# Jest
npm test -- components

# Vitest
npm run test -- components/
```

### 4. End-to-End 測試 (E2E Tests)

**目標**: 測試完整的使用者流程

**覆蓋範圍**:
- 登入流程
- 完整互動題庫流程
- 音效學習流程

**工具與框架**:
- **Next.js/React**: Playwright 或 Cypress
- **實機測試**: 連接真實硬體

### 5. 硬體測試 (Hardware Tests)

**目標**: 測試硬體模組功能

**覆蓋範圍**:
- RFID 感應功能
- 藍牙通訊
- 音效播放
- LED 控制

**測試方式**: 手動測試或自動化測試腳本

## 測試檔案結構

### Dart/Flutter 測試結構

```
test/
├── domain/
│   ├── entities/
│   │   ├── sound_object_test.dart
│   │   ├── quiz_item_test.dart
│   │   └── device_info_test.dart
│   ├── value_objects/
│   │   ├── uid_test.dart
│   │   └── audio_file_id_test.dart
│   └── repositories/
│       └── bluetooth_repository_test.dart
├── application/
│   ├── use_cases/
│   │   ├── connect_device_use_case_test.dart
│   │   ├── send_quiz_command_use_case_test.dart
│   │   └── play_sound_use_case_test.dart
│   └── services/
│       ├── bluetooth_service_test.dart
│       └── audio_service_test.dart
├── infrastructure/
│   ├── bluetooth/
│   │   ├── bluetooth_manager_test.dart
│   │   └── command_builder_test.dart
│   └── repositories/
│       └── bluetooth_repository_impl_test.dart
├── presentation/
│   ├── widgets/
│   │   ├── sound_card_test.dart
│   │   └── quiz_item_test.dart
│   └── pages/
│       ├── login_page_test.dart
│       └── interactive_quiz_page_test.dart
└── helpers/
    ├── mock_bluetooth_device.dart
    ├── test_fixtures.dart
    └── test_helpers.dart

integration_test/
├── app_test.dart
├── quiz_flow_test.dart
└── bluetooth_communication_test.dart
```

## 測試撰寫規範

### 命名規範

#### 測試檔案命名
- 格式: `<原始檔名>.test.ts` 或 `<原始檔名>.test.tsx`
- 範例: `sound-object.ts` → `sound-object.test.ts`
- 範例: `SoundCard.tsx` → `SoundCard.test.tsx`

#### 測試函式命名

使用描述性命名，遵循格式:
```
test('should [預期行為] when [條件]', () => { ... });
```

**範例**:
```typescript
test('should return true when UIDs match', () => { ... });
test('should throw error when audioId is invalid', () => { ... });
test('should serialize to correct JSON format', () => { ... });
```

### 測試結構 (AAA Pattern)

所有測試遵循 **Arrange-Act-Assert** 結構:

```typescript
test('should create PlayQuizCommand with correct values', () => {
  // Arrange - 準備測試資料
  const audioId = new AudioFileId(1);
  const uid = Uid.fromHexString('53:17:CA:13:13:00:01');
  
  // Act - 執行被測試的行為
  const command = new PlayQuizCommand(audioId, uid);
  
  // Assert - 驗證結果
  expect(command.audioId).toEqual(audioId);
  expect(command.correctUid).toEqual(uid);
  expect(command.commandType).toBe('PLAY_QUIZ');
});
```

### Mock 與 Stub

使用 `jest.mock` 或 `vitest.mock` 來建立 Mock 物件:

```typescript
import { vi } from 'vitest';

// Mock 介面實作
const mockBluetoothManager = {
  sendCommand: vi.fn(),
  connect: vi.fn(),
  disconnect: vi.fn(),
} as unknown as IBluetoothManager;

describe('SendQuizCommandUseCase', () => {
  let useCase: SendQuizCommandUseCase;
  
  beforeEach(() => {
    vi.clearAllMocks();
    useCase = new SendQuizCommandUseCase(mockBluetoothManager);
  });
  
  test('should send command via bluetooth manager', async () => {
    // Arrange
    const command = new PlayQuizCommand(
      new AudioFileId(1),
      Uid.fromHexString('53:17:CA:13:13:00:01')
    );
    
    vi.mocked(mockBluetoothManager.sendCommand).mockResolvedValue(true);
    
    // Act
    const result = await useCase.execute(command);
    
    // Assert
    expect(result).toBe(true);
    expect(mockBluetoothManager.sendCommand).toHaveBeenCalledWith(command);
    expect(mockBluetoothManager.sendCommand).toHaveBeenCalledTimes(1);
  });
});
```

## 測試範例

### 範例 1: Value Object 測試

```typescript
// __tests__/domain/value-objects/uid.test.ts

import { describe, test, expect } from 'vitest';
import { Uid } from '@/domain/value-objects/uid';

describe('Uid', () => {
  test('should create Uid from hex string', () => {
    // Arrange
    const hexString = '53:17:CA:13:13:00:01';
    
    // Act
    const uid = Uid.fromHexString(hexString);
    
    // Assert
    expect(uid.bytes).toEqual([0x53, 0x17, 0xCA, 0x13, 0x13, 0x00, 0x01]);
    expect(uid.size).toBe(7);
  });

  test('should convert Uid to hex string', () => {
    // Arrange
    const uid = new Uid([0x53, 0x17, 0xCA, 0x13, 0x13, 0x00, 0x01]);
    
    // Act
    const hexString = uid.toHexString();
    
    // Assert
    expect(hexString).toBe('53:17:CA:13:13:00:01');
  });

  test('should return true when UIDs match', () => {
    // Arrange
    const uid1 = new Uid([0x53, 0x17, 0xCA, 0x13, 0x13, 0x00, 0x01]);
    const uid2 = new Uid([0x53, 0x17, 0xCA, 0x13, 0x13, 0x00, 0x01]);
    
    // Act
    const result = uid1.matches(uid2);
    
    // Assert
    expect(result).toBe(true);
    expect(uid1.equals(uid2)).toBe(true);
  });

  test('should return false when UIDs do not match', () => {
    // Arrange
    const uid1 = new Uid([0x53, 0x17, 0xCA, 0x13, 0x13, 0x00, 0x01]);
    const uid2 = new Uid([0x53, 0x1D, 0xCA, 0x13, 0x13, 0x00, 0x01]);
    
    // Act
    const result = uid1.matches(uid2);
    
    // Assert
    expect(result).toBe(false);
    expect(uid1.equals(uid2)).toBe(false);
  });

  test('should return false when UIDs have different sizes', () => {
    // Arrange
    const uid1 = new Uid([0x53, 0x17, 0xCA, 0x13, 0x13, 0x00, 0x01]);
    const uid2 = new Uid([0x53, 0x17, 0xCA, 0x13]);
    
    // Act
    const result = uid1.matches(uid2);
    
    // Assert
    expect(result).toBe(false);
  });
});
```

### 範例 2: Entity 測試

```typescript
// __tests__/domain/entities/sound-object.test.ts

import { describe, test, expect } from 'vitest';
import { createSoundObject, soundObjectToJson, soundObjectFromJson } from '@/domain/entities/sound-object';
import { Uid } from '@/domain/value-objects/uid';
import { AudioFileId } from '@/domain/value-objects/audio-file-id';

describe('SoundObject', () => {
  test('should create SoundObject with required fields', () => {
    // Arrange & Act
    const soundObject = createSoundObject({
      id: 'sound_001',
      name: '鬧鐘',
      audioFileId: 1,
      uid: '53:17:CA:13:13:00:01',
    });
    
    // Assert
    expect(soundObject.id.value).toBe('sound_001');
    expect(soundObject.name).toBe('鬧鐘');
    expect(soundObject.audioFileId.value).toBe(1);
    expect(soundObject.uid.toHexString()).toBe('53:17:CA:13:13:00:01');
  });

  test('should serialize to JSON correctly', () => {
    // Arrange
    const soundObject = createSoundObject({
      id: 'sound_001',
      name: '鬧鐘',
      audioFileId: 1,
      uid: '53:17:CA:13:13:00:01',
      description: '早晨鬧鐘聲',
    });
    
    // Act
    const json = soundObjectToJson(soundObject);
    
    // Assert
    expect(json.id).toBe('sound_001');
    expect(json.name).toBe('鬧鐘');
    expect(json.audioFileId).toBe(1);
    expect(json.uid).toBe('53:17:CA:13:13:00:01');
    expect(json.description).toBe('早晨鬧鐘聲');
  });

  test('should deserialize from JSON correctly', () => {
    // Arrange
    const json = {
      id: 'sound_001',
      name: '鬧鐘',
      audioFileId: 1,
      uid: '53:17:CA:13:13:00:01',
      description: '早晨鬧鐘聲',
    };
    
    // Act
    const soundObject = soundObjectFromJson(json);
    
    // Assert
    expect(soundObject.id.value).toBe('sound_001');
    expect(soundObject.name).toBe('鬧鐘');
    expect(soundObject.audioFileId.value).toBe(1);
    expect(soundObject.description).toBe('早晨鬧鐘聲');
  });

  test('should update with new fields', () => {
    // Arrange
    const original = createSoundObject({
      id: 'sound_001',
      name: '鬧鐘',
      audioFileId: 1,
      uid: '53:17:CA:13:13:00:01',
    });
    
    // Act
    const updated = { ...original, name: '新鬧鐘' };
    
    // Assert
    expect(updated.name).toBe('新鬧鐘');
    expect(updated.id).toEqual(original.id);
    expect(updated.audioFileId).toEqual(original.audioFileId);
  });
});
```

### 範例 3: Use Case 測試

```typescript
// __tests__/application/use-cases/send-quiz-command.use-case.test.ts

import { describe, test, expect, beforeEach, vi } from 'vitest';
import { SendQuizCommandUseCase } from '@/application/use-cases/send-quiz-command.use-case';
import { PlayQuizCommand } from '@/domain/commands/play-quiz-command';
import { IBluetoothRepository } from '@/domain/repositories/bluetooth-repository';
import { DeviceNotConnectedError } from '@/domain/errors/device-not-connected-error';

const mockRepository: IBluetoothRepository = {
  sendCommand: vi.fn(),
  connect: vi.fn(),
  disconnect: vi.fn(),
  isConnected: vi.fn(),
} as unknown as IBluetoothRepository;

describe('SendQuizCommandUseCase', () => {
  let useCase: SendQuizCommandUseCase;

  beforeEach(() => {
    vi.clearAllMocks();
    useCase = new SendQuizCommandUseCase(mockRepository);
  });

  test('should send command successfully when device is connected', async () => {
    // Arrange
    const command = new PlayQuizCommand(
      new AudioFileId(1),
      Uid.fromHexString('53:17:CA:13:13:00:01')
    );
    
    vi.mocked(mockRepository.isConnected).mockReturnValue(true);
    vi.mocked(mockRepository.sendCommand).mockResolvedValue(true);
    
    // Act
    const result = await useCase.execute(command);
    
    // Assert
    expect(result).toBe(true);
    expect(mockRepository.sendCommand).toHaveBeenCalledWith(command);
    expect(mockRepository.sendCommand).toHaveBeenCalledTimes(1);
  });

  test('should throw error when device is not connected', async () => {
    // Arrange
    const command = new PlayQuizCommand(
      new AudioFileId(1),
      Uid.fromHexString('53:17:CA:13:13:00:01')
    );
    
    vi.mocked(mockRepository.isConnected).mockReturnValue(false);
    
    // Act & Assert
    await expect(useCase.execute(command)).rejects.toThrow(DeviceNotConnectedError);
    
    expect(mockRepository.sendCommand).not.toHaveBeenCalled();
  });

  test('should return false when send fails', async () => {
    // Arrange
    const command = new PlayQuizCommand(
      new AudioFileId(1),
      Uid.fromHexString('53:17:CA:13:13:00:01')
    );
    
    vi.mocked(mockRepository.isConnected).mockReturnValue(true);
    vi.mocked(mockRepository.sendCommand).mockResolvedValue(false);
    
    // Act
    const result = await useCase.execute(command);
    
    // Assert
    expect(result).toBe(false);
  });
});
```

### 範例 4: React 元件測試

```typescript
// __tests__/components/sound-card.test.tsx

import { describe, test, expect, vi } from 'vitest';
import { render, screen, fireEvent } from '@testing-library/react';
import { SoundCard } from '@/components/features/sound/sound-card';
import { createSoundObject } from '@/domain/entities/sound-object';

describe('SoundCard Component', () => {
  test('should display sound object name', () => {
    // Arrange
    const soundObject = createSoundObject({
      id: 'sound_001',
      name: '鬧鐘',
      audioFileId: 1,
      uid: '53:17:CA:13:13:00:01',
    });
    
    // Act
    render(<SoundCard soundObject={soundObject} />);
    
    // Assert
    expect(screen.getByText('鬧鐘')).toBeInTheDocument();
  });

  test('should call onTap when clicked', () => {
    // Arrange
    const soundObject = createSoundObject({
      id: 'sound_001',
      name: '鬧鐘',
      audioFileId: 1,
      uid: '53:17:CA:13:13:00:01',
    });
    const handleTap = vi.fn();
    
    // Act
    render(<SoundCard soundObject={soundObject} onTap={handleTap} />);
    fireEvent.click(screen.getByRole('button'));
    
    // Assert
    expect(handleTap).toHaveBeenCalledTimes(1);
  });
});
```

## 測試覆蓋率

### 目標覆蓋率

| 分類 | 目標 |
|------|------|
| 總覆蓋率 | ≥ 80% |
| Domain Layer | ≥ 90% |
| Application Layer | ≥ 85% |
| Infrastructure Layer | ≥ 70% |
| Presentation Layer | ≥ 60% |

### 檢查覆蓋率

```bash
# Vitest 覆蓋率
npm run test -- --coverage

# Jest 覆蓋率
npm test -- --coverage

# 查看報告
open coverage/index.html
```

### 排除檔案

在 `vitest.config.ts` 或 `jest.config.js` 中設定排除檔案:

```typescript
// vitest.config.ts
export default defineConfig({
  test: {
    coverage: {
      exclude: [
        '**/*.test.ts',
        '**/*.test.tsx',
        '**/node_modules/**',
        '**/.next/**',
      ],
    },
  },
});
```

## 持續整合 (CI)

### GitHub Actions 設定範例

```yaml
# .github/workflows/test.yml
name: Tests

on: [push, pull_request]

jobs:
  test:
    runs-on: ubuntu-latest
    
    steps:
      - uses: actions/checkout@v3
      
      - uses: subosito/flutter-action@v2
        with:
          flutter-version: '3.16.0'
      
      - name: Install dependencies
        run: flutter pub get
      
      - name: Run tests
        run: flutter test --coverage
      
      - name: Check coverage
        run: |
          sudo apt-get install lcov
          lcov --summary coverage/lcov.info
          
      - name: Upload coverage
        uses: codecov/codecov-action@v3
        with:
          files: ./coverage/lcov.info
```

## 測試最佳實踐

### DO ✓

1. **測試行為，不是實作**: 測試公開介面，而非內部實作細節
2. **每個測試只驗證一件事**: 保持測試簡單且專注
3. **使用描述性命名**: 測試名稱應清楚說明測試內容
4. **獨立測試**: 測試之間不應有依賴關係
5. **使用 setUp 和 tearDown**: 適當初始化和清理測試環境

### DON'T ✗

1. **不要測試第三方套件**: 假設第三方套件已經過測試
2. **不要過度 Mock**: 只 Mock 外部依賴，不要 Mock 被測試單元
3. **不要忽略邊界條件**: 測試極端情況和錯誤路徑
4. **不要寫脆弱的測試**: 避免測試與實作細節過度耦合
5. **不要跳過失敗的測試**: 修復或移除失敗的測試

## 測試檢查清單

### 功能開發前

- [ ] 閱讀相關規範文件（`./specs/`）
- [ ] 確認測試策略（單元/整合/E2E）
- [ ] 準備測試資料和 Mock 物件

### 功能開發中

- [ ] 先寫失敗的測試
- [ ] 實作最小可行程式碼使測試通過
- [ ] 重構程式碼（保持測試通過）
- [ ] 補充邊界條件測試

### 功能開發後

- [ ] 所有測試通過
- [ ] 測試覆蓋率達標（≥80%）
- [ ] 無 Linter 錯誤
- [ ] 程式碼審查通過

## 附錄

### 測試工具清單

#### Dart/Flutter
- `flutter_test`: 官方測試框架
- `mocktail`: Mock 框架
- `integration_test`: 整合測試
- `golden_toolkit`: UI 截圖測試

#### C++/Arduino
- Google Test (GTest): 單元測試框架
- 手動測試腳本

### 參考資源

- [Flutter Testing Documentation](https://docs.flutter.dev/testing)
- [Effective Dart: Testing](https://dart.dev/guides/language/effective-dart/testing)
- [Test-Driven Development (TDD)](https://en.wikipedia.org/wiki/Test-driven_development)

