# 資料模型規範

## 型別定義原則

1. **強型別**: 所有資料結構必須明確定義型別（TypeScript）
2. **不可變性**: 優先使用 `readonly` 和 `const`
3. **值物件**: 關鍵識別符使用 Value Object 封裝
4. **空安全**: 使用 TypeScript 的 strict null checks

## 核心實體 (Entities)

### SoundObject

```typescript
interface SoundObject {
  readonly id: SoundObjectId;
  readonly name: string;
  readonly audioFileId: AudioFileId;
  readonly uid: Uid;
  readonly description?: string;
  readonly imageUrl?: string;
}

function createSoundObject(data: {
  id: string;
  name: string;
  audioFileId: number;
  uid: string;
  description?: string;
  imageUrl?: string;
}): SoundObject {
  return {
    id: new SoundObjectId(data.id),
    name: data.name,
    audioFileId: new AudioFileId(data.audioFileId),
    uid: Uid.fromHexString(data.uid),
    description: data.description,
    imageUrl: data.imageUrl,
  };
}

function soundObjectToJson(obj: SoundObject): Record<string, unknown> {
  return {
    id: obj.id.value,
    name: obj.name,
    audioFileId: obj.audioFileId.value,
    uid: obj.uid.toHexString(),
    description: obj.description,
    imageUrl: obj.imageUrl,
  };
}

function soundObjectFromJson(json: Record<string, unknown>): SoundObject {
  return createSoundObject({
    id: json.id as string,
    name: json.name as string,
    audioFileId: json.audioFileId as number,
    uid: json.uid as string,
    description: json.description as string | undefined,
    imageUrl: json.imageUrl as string | undefined,
  });
}
```

### QuizItem

```typescript
interface QuizItem {
  readonly id: QuizItemId;
  readonly question: string;
  readonly questionAudioId: AudioFileId;
  readonly correctAnswerId: SoundObjectId;
  readonly options: readonly SoundObjectId[];
  readonly difficulty: number;
}

function createQuizItem(data: {
  id: string;
  question: string;
  questionAudioId: number;
  correctAnswerId: string;
  options: string[];
  difficulty: number;
}): QuizItem {
  return {
    id: new QuizItemId(data.id),
    question: data.question,
    questionAudioId: new AudioFileId(data.questionAudioId),
    correctAnswerId: new SoundObjectId(data.correctAnswerId),
    options: data.options.map((id) => new SoundObjectId(id)),
    difficulty: data.difficulty,
  };
}

function quizItemToJson(item: QuizItem): Record<string, unknown> {
  return {
    id: item.id.value,
    question: item.question,
    questionAudioId: item.questionAudioId.value,
    correctAnswerId: item.correctAnswerId.value,
    options: item.options.map((o) => o.value),
    difficulty: item.difficulty,
  };
}

function quizItemFromJson(json: Record<string, unknown>): QuizItem {
  return createQuizItem({
    id: json.id as string,
    question: json.question as string,
    questionAudioId: json.questionAudioId as number,
    correctAnswerId: json.correctAnswerId as string,
    options: (json.options as unknown[]) as string[],
    difficulty: json.difficulty as number,
  });
}
```

### DeviceInfo

```typescript
interface DeviceInfo {
  readonly deviceId: string;
  readonly deviceName: string;
  readonly macAddress: string;
  readonly deviceType: DeviceType;
  readonly signalStrength: number;
}

enum DeviceType {
  SensorModule = 'sensorModule',
  SoundButton = 'soundButton',
}
```

### User

```typescript
interface User {
  readonly id: UserId;
  readonly username: string;
  readonly displayName: string;
  readonly createdAt: Date;
}

function userToJson(user: User): Record<string, unknown> {
  return {
    id: user.id.value,
    username: user.username,
    displayName: user.displayName,
    createdAt: user.createdAt.toISOString(),
  };
}

function userFromJson(json: Record<string, unknown>): User {
  return {
    id: new UserId(json.id as string),
    username: json.username as string,
    displayName: json.displayName as string,
    createdAt: new Date(json.createdAt as string),
  };
}
```

## 值物件 (Value Objects)

### Uid

```typescript
class Uid {
  readonly bytes: readonly number[];

  constructor(bytes: number[]) {
    this.bytes = Object.freeze([...bytes]);
  }

  get size(): number {
    return this.bytes.length;
  }

  static fromHexString(hexString: string): Uid {
    const parts = hexString.split(':');
    const bytes = parts.map((part) => parseInt(part, 16));
    return new Uid(bytes);
  }

  toHexString(): string {
    return this.bytes
      .map((b) => b.toString(16).toUpperCase().padStart(2, '0'))
      .join(':');
  }

  matches(other: Uid): boolean {
    if (this.bytes.length !== other.bytes.length) return false;
    for (let i = 0; i < this.bytes.length; i++) {
      if (this.bytes[i] !== other.bytes[i]) return false;
    }
    return true;
  }

  equals(other: Uid): boolean {
    return this.matches(other);
  }

  toString(): string {
    return this.toHexString();
  }
}
```

### AudioFileId

```typescript
class AudioFileId {
  readonly value: number;

  constructor(value: number) {
    if (value < 1 || value > 9999) {
      throw new Error(`AudioFileId must be between 1 and 9999, got ${value}`);
    }
    this.value = value;
  }

  get isValid(): boolean {
    return this.value >= 1 && this.value <= 9999;
  }

  toFileName(): string {
    return this.value.toString().padStart(4, '0') + '.mp3';
  }

  equals(other: AudioFileId): boolean {
    return this.value === other.value;
  }

  toString(): string {
    return `AudioFileId(${this.value})`;
  }
}
```

### ID 型別

```typescript
abstract class EntityId<T> {
  readonly value: T;

  constructor(value: T) {
    this.value = value;
  }

  equals(other: EntityId<T>): boolean {
    return this.value === other.value;
  }

  toString(): string {
    return String(this.value);
  }
}

class SoundObjectId extends EntityId<string> {
  constructor(value: string) {
    super(value);
  }
}

class QuizItemId extends EntityId<string> {
  constructor(value: string) {
    super(value);
  }
}

class UserId extends EntityId<string> {
  constructor(value: string) {
    super(value);
  }
}
```

## 指令模型 (Commands)

### Command 基礎介面

```typescript
interface Command {
  readonly commandType: string;
  toJson(): Record<string, unknown>;
}

class PlayQuizCommand implements Command {
  readonly commandType = 'PLAY_QUIZ';
  readonly audioId: AudioFileId;
  readonly correctUid: Uid;

  constructor(audioId: AudioFileId, correctUid: Uid) {
    this.audioId = audioId;
    this.correctUid = correctUid;
  }

  toJson(): Record<string, unknown> {
    return {
      command: this.commandType,
      audioId: this.audioId.value,
      correctUID: this.correctUid.toHexString(),
    };
  }

  static fromJson(json: Record<string, unknown>): PlayQuizCommand {
    return new PlayQuizCommand(
      new AudioFileId(json.audioId as number),
      Uid.fromHexString(json.correctUID as string)
    );
  }
}

class PlaySoundCommand implements Command {
  readonly commandType = 'PLAY_SOUND';
  readonly audioId: AudioFileId;

  constructor(audioId: AudioFileId) {
    this.audioId = audioId;
  }

  toJson(): Record<string, unknown> {
    return {
      command: this.commandType,
      audioId: this.audioId.value,
    };
  }

  static fromJson(json: Record<string, unknown>): PlaySoundCommand {
    return new PlaySoundCommand(new AudioFileId(json.audioId as number));
  }
}

class SetVolumeCommand implements Command {
  readonly commandType = 'SET_VOLUME';
  readonly volume: number;

  constructor(volume: number) {
    if (volume < 0 || volume > 30) {
      throw new Error(`Volume must be between 0 and 30, got ${volume}`);
    }
    this.volume = volume;
  }

  get isValid(): boolean {
    return this.volume >= 0 && this.volume <= 30;
  }

  toJson(): Record<string, unknown> {
    return {
      command: this.commandType,
      volume: this.volume,
    };
  }

  static fromJson(json: Record<string, unknown>): SetVolumeCommand {
    return new SetVolumeCommand(json.volume as number);
  }
}
```

## 狀態模型 (State)

### DeviceConnectionState

```typescript
enum DeviceConnectionState {
  Disconnected = 'disconnected',
  Scanning = 'scanning',
  Connecting = 'connecting',
  Connected = 'connected',
  Disconnecting = 'disconnecting',
  Error = 'error',
}
```

### QuizSession

```typescript
interface QuizSession {
  readonly sessionId: string;
  readonly quizItems: readonly QuizItem[];
  readonly currentIndex: number;
  readonly attempts: readonly QuizAttempt[];
  readonly startedAt: Date;
  readonly completedAt?: Date;
}

function getCurrentQuiz(session: QuizSession): QuizItem {
  return session.quizItems[session.currentIndex];
}

function isQuizCompleted(session: QuizSession): boolean {
  return session.currentIndex >= session.quizItems.length;
}

function updateQuizSession(
  session: QuizSession,
  updates: Partial<Pick<QuizSession, 'currentIndex' | 'attempts' | 'completedAt'>>
): QuizSession {
  return {
    ...session,
    ...updates,
  };
}
```

### QuizAttempt

```typescript
interface QuizAttempt {
  readonly quizItemId: QuizItemId;
  readonly answerId: SoundObjectId;
  readonly isCorrect: boolean;
  readonly attemptedAt: Date;
}

function quizAttemptToJson(attempt: QuizAttempt): Record<string, unknown> {
  return {
    quizItemId: attempt.quizItemId.value,
    answerId: attempt.answerId.value,
    isCorrect: attempt.isCorrect,
    attemptedAt: attempt.attemptedAt.toISOString(),
  };
}

function quizAttemptFromJson(json: Record<string, unknown>): QuizAttempt {
  return {
    quizItemId: new QuizItemId(json.quizItemId as string),
    answerId: new SoundObjectId(json.answerId as string),
    isCorrect: json.isCorrect as boolean,
    attemptedAt: new Date(json.attemptedAt as string),
  };
}
```

## 預設資料

### 預設聲音物件

```typescript
export const DefaultSoundObjects = {
  alarm: createSoundObject({
    id: 'sound_001',
    name: '鬧鐘',
    audioFileId: 1,
    uid: '53:17:CA:13:13:00:01',
  }),

  stove: createSoundObject({
    id: 'sound_002',
    name: '瓦斯爐',
    audioFileId: 2,
    uid: '53:1D:CA:13:13:00:01',
  }),

  cardC: createSoundObject({
    id: 'sound_003',
    name: '卡片C',
    audioFileId: 3,
    uid: '53:16:CA:13:13:00:01',
  }),

  cardD: createSoundObject({
    id: 'sound_004',
    name: '卡片D',
    audioFileId: 4,
    uid: '53:1E:CA:13:13:00:01',
  }),

  cardE: createSoundObject({
    id: 'sound_005',
    name: '卡片E',
    audioFileId: 5,
    uid: '04:01:C3:BD:31:02:89',
  }),
} as const;

export const allSoundObjects = Object.values(DefaultSoundObjects);
```

## 型別轉換規則

### JSON 序列化
- 所有實體必須提供序列化/反序列化函式
- 使用明確的型別轉換（`as string`, `as number` 等）
- Date 使用 ISO 8601 格式字串
- 使用 TypeScript 的型別斷言和型別守衛確保型別安全

### 硬體通訊
- UID 使用冒號分隔的十六進位字串（例: `53:17:CA:13:13:00:01`）
- Audio ID 使用整數（1-9999）
- 所有指令使用 JSON 格式傳輸
