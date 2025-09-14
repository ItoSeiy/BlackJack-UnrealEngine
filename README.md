# UnrealEngineスキル取得のためにBlackJackを作るプロジェクト

## 学習メモ

適宜ヘッダファイルやcppファイルに学んだ概念をメモしている。
UE特有の概念は以下に記載

### UObject

- **役割**: UEのリフレクションシステムとガベージコレクションの管理下にあるクラス。ゲーム世界には直接配置されない、データやロジックの基盤。
- **Unityに例えると**: ScriptableObject、またはMonoBehaviourを継承しない純粋なクラス。
- **例**: UCard, UHand, UDeck, UUserWidget (UI要素)
    - クラスの接頭辞にUを付けるのが命名規則
- **今回のプロジェクトでの役割**: ゲームのルールとデータを保持する「モデル」として機能。

### AActor (接頭辞: A)

- **役割**: ゲームの3D空間に「存在できる」すべてのオブジェクトの基本クラス。位置、回転、スケールを持ち、コンポーネントをアタッチして機能を追加できる。
- **Unityに例えると**: GameObjectと、それにアタッチされたMonoBehaviourの組み合わせ。
- **例**: ABlackJackGameMode, ABlackJackPlayerController, APawn, AStaticMeshActor
    - クラスの接頭辞にAを付けるのが命名規則
- **今回のプロジェクトでの役割**:
    - ABlackJackGameMode: ゲームのルールと状態を定義する「ゲームマネージャー」。
    - ABlackJackPlayerController: プレイヤーからの入力を受け付け、アクションを伝える「入力ハンドラー」。

### APawn (接頭辞: A)

- **役割**: AActorのサブクラス。ゲーム世界に存在する物理的な存在 (プレイヤーキャラクターなど)
  。PlayerControllerやAIControllerによってPossess(所有)されることで操作可能になる。
- **Unityに例えると**: CharacterControllerやRigidbody、プロジェクト固有のキャラ制御コンポーネントなど。
- **今回のプロジェクトでの役割**: 3D空間を動き回る要素がないため、今回は未使用。

### Pure C++ Struct (接頭辞: F)

- **役割**: UObjectやAActorのオーバーヘッドを持たない、純粋なC++の軽量データ構造体。ガベージコレクションの管理下にないため、パフォーマンスが最優先される場合に使う。
- **Unityに例えると**: structキーワードで定義する値型 (Vector3, Quaternionなど)。
- **例**: FVector, FString, FTransform, FRandomStream。
    - 構造体の接頭辞にFを付けるのが命名規則
- **今回のプロジェクトでの役割**: FRandomStreamは、乱数生成に必要なデータを保持する「値型」として機能。

### Template Containers (接頭辞: T)

- **役割**: Unreal Engineが独自に提供する汎用コンテナクラス (動的配列、マップ、セットなど)。C++標準ライブラリ(STL)
  に似ているが、UEのメモリ管理と連携するように最適化されている。
- **Unityに例えると**: List<T>, Dictionary<TKey, TValue>。
- **例**: TArray<UCard*>, TMap<FString, int32>。
    - クラスの接頭辞にTを付けるのが命名規則
- **今回のプロジェクトでの役割**: TArrayは、UDeckとUHandでカードを管理するための「動的配列」として機能。

## プロジェクト構造

```
Source/BlackJack/
├── Runtime/
│   ├── Behaviour/
│   │   ├── BlackJackGameMode.cpp
│   │   └── BlackJackGameMode.h
│   ├── Core/
│   │   ├── Card.cpp
│   │   ├── Card.h
│   │   ├── Deck.cpp
│   │   ├── Deck.h
│   │   ├── Hand.cpp
│   │   └── Hand.h
│   └── UI/
├── BlackJack.cpp
└── BlackJack.h
```