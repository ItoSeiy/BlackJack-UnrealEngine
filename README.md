# UnrealEngineスキル取得のためにBlackJackを作るプロジェクト

## 実行動画
[YouTube](youtube.com/watch?v=kHBpOV9xmGI&feature=youtu.be)

## プロジェクト構造

外部ライブラリについて
ソースコードについては外部のものを一切利用しておりません。
3Dオブジェクトについては外部の有料アセットを利用しているため、プライベートなサブモジュールに分けております。

```
Source/BlackJack/
├── Runtime/
│   ├── Behaviour/                    # ゲームフロー制御
│   │   ├── BlackJackGameMode.cpp     # ゲームルール・進行管理
│   │   ├── BlackJackGameMode.h
│   │   ├── BlackJackGameState.cpp    # ゲーム状態管理
│   │   ├── BlackJackGameState.h
│   │   ├── BlackJackPlayerController.cpp  # プレイヤー入力処理
│   │   └── BlackJackPlayerController.h
│   ├── Core/                          # ゲームのコアロジック
│   │   ├── Card.cpp                  # カードクラス
│   │   ├── Card.h
│   │   ├── Deck.cpp                  # デッキクラス（山札）
│   │   ├── Deck.h
│   │   ├── Hand.cpp                  # 手札クラス
│   │   └── Hand.h
│   └── Interface/                    # ブループリント連携
│       └── BPCard.h                  # カードインターフェース
├── BlackJack.cpp                     # モジュール定義
└── BlackJack.h

Content/
├── Blueprints/
│   ├── Behaviour/                     # ゲームフロー関連のブループリント
│   │   ├── BP_BlackJackGameMode.uasset
│   │   └── BP_BlackJackPlayerController.uasset
│   ├── Library/                       # ブループリント関数ライブラリ
│   │   └── BPL_CardConverter.uasset   # 外部アセットとのEnum変化
│   └── UI/                            # ゲーム画面UI
│       └── WBP_GameScreen.uasset
├── Levels/                            # ゲームレベル
│   └── L_Main.umap
└── ThirdParty/                        # 3Dオブジェクトやカードの外部の有料アセット
```

## クラス図

```mermaid
classDiagram
    %% Core Classes (UObject)
    class UCard {
        +int32 Rank
        +EBlackJackSuit Suit
        +void SetValue(EBlackJackSuit, int32)
        +int32 GetValue()
    }

    class UDeck {
        -TArray~UCard*~ Cards
        +void InitializeDeck(int32 DeckCount)
        +UCard* DrawCard()
        +TArray~UCard*~ GetCards()
    }

    class UHand {
        -TArray~UCard*~ Cards
        +void AddCard(UCard*)
        +int32 GetTotalValue()
        +bool IsBust()
        +TArray~UCard*~ GetCards()
        +void ClearHand()
    }

    %% Actor Classes
    class ABlackJackGameMode {
        -UDeck* Deck
        -UHand* PlayerHand
        -UHand* DealerHand
        -TArray~AActor*~ CardActorPool
        -TArray~AActor*~ PlayerHandActors
        -TArray~AActor*~ DealerHandActors
        -TSubclassOf~AActor~ CardBlueprint
        -AActor* DeckLocation
        -AActor* PlayerHandStartLocation
        -AActor* DealerHandStartLocation
        -float CardZOffset
        -FVector HandCardOffset
        -int32 DeckCount
        -int32 InitialDeckSize
        +void StartGame()
        +void PlayerHit()
        +void PlayerStand()
        +void InitializeGame()
        +void RestartGame()
        +FOnDealSequenceStart OnDealSequenceStart
        +FOnPlayerHitAnimation OnPlayerHitAnimation
        -void StartDealerTurn()
        -void DetermineWinner()
        -void SpawnCardActors()
        -void DealInitialCards()
        -void DealCardToHand()
        -FDealAnimationInfo DealCard(UHand*, bool)
        -FDealAnimationInfo CreateCardAnimationInfo(AActor*, int32, bool)
        -void ClearHands()
        -void CheckAndResetDeckIfNeeded()
        -void ResetDeck()
    }

    class ABlackJackGameState {
        +EBlackJackGamePhase CurrentGamePhase
        +void SetGamePhase(EBlackJackGamePhase)
        +bool IsPlayerInputAllowed()
        +FString ToString(EBlackJackGamePhase)
        +void NotifyAnimationComplete(FName, bool)
        +FOnGamePhaseChanged OnGamePhaseChanged
    }

    class ABlackJackPlayerController {
        +void Hit()
        +void Stand()
        +void Restart()
        -void SetupInputComponent()
    }

    %% Interface
    class IBPCard {
        <<interface>>
        +void SetupCard(EBlackJackSuit, int32)
        +void RotateCard()
        +void AnimateMove(FVector, bool)
    }

    class UBPCard {
        <<interface base>>
    }

    %% Structs
    class FDealAnimationInfo {
        <<struct>>
        +AActor* CardActor
        +FVector TargetLocation
        +bool bOnlyFaceUpRotate
        +bool bFaceUp
    }

    %% Base Classes
    class UObject {
        <<Engine Class>>
    }

    class AGameModeBase {
        <<Engine Class>>
    }

    class AGameStateBase {
        <<Engine Class>>
    }

    class APlayerController {
        <<Engine Class>>
    }

    class UInterface {
        <<Engine Class>>
    }

    %% Inheritance
    UCard --|> UObject
    UDeck --|> UObject
    UHand --|> UObject
    ABlackJackGameMode --|> AGameModeBase
    ABlackJackGameState --|> AGameStateBase
    ABlackJackPlayerController --|> APlayerController
    UBPCard --|> UInterface
    IBPCard ..|> UBPCard

    %% Relationships
    ABlackJackGameMode --> UDeck : owns
    ABlackJackGameMode --> UHand : owns (Player/Dealer)
    ABlackJackGameMode --> FDealAnimationInfo : creates
    UDeck --> UCard : contains
    UHand --> UCard : contains
    ABlackJackGameMode --> ABlackJackGameState : uses
    ABlackJackPlayerController --> ABlackJackGameMode : controls

    %% Enums
    class EBlackJackSuit {
        <<enumeration>>
        Spades
        Hearts
        Diamonds
        Clubs
    }

    class EBlackJackGamePhase {
        <<enumeration>>
        None
        InitialDeal
        PlayerTurn
        DealerTurn
        WaitingForRestart
    }

    %% Enum Usage
    UCard --> EBlackJackSuit : uses
    ABlackJackGameState --> EBlackJackGamePhase : uses
    IBPCard --> EBlackJackSuit : uses
```

## 学習メモ

適宜READMEやヘッダファイルやcppファイルに学んだ概念をメモしている。

### UObject

- **役割**: UEのリフレクションシステムとガベージコレクションの管理下にあるクラス。ゲーム世界には直接配置されない、データやロジックの基盤。
- **Unityに例えると**: ScriptableObject、またはMonoBehaviourを継承しない純粋なクラス。
- **例**: UCard, UHand, UDeck, UUserWidget (UI要素)
    - クラスの接頭辞にUを付けるのが命名規則
- **今回のプロジェクトでの役割**: ゲームのルールとデータを保持する「モデル」として機能。

### AActor

- **役割**: ゲームの3D空間に「存在できる」すべてのオブジェクトの基本クラス。位置、回転、スケールを持ち、コンポーネントをアタッチして機能を追加できる。
- **Unityに例えると**: GameObjectと、それにアタッチされたMonoBehaviourの組み合わせ。
- **例**: ABlackJackGameMode, ABlackJackPlayerController, APawn, AStaticMeshActor
    - クラスの接頭辞にAを付けるのが命名規則
- **今回のプロジェクトでの役割**:
    - ABlackJackGameMode: ゲームのルールと状態を定義する「ゲームマネージャー」。
    - ABlackJackPlayerController: プレイヤーからの入力を受け付け、アクションを伝える「入力ハンドラー」。

### APawn

- **役割**: AActorのサブクラス。ゲーム世界に存在する物理的な存在 (プレイヤーキャラクターなど)
  。PlayerControllerやAIControllerによってPossess(所有)されることで操作可能になる。
- **Unityに例えると**: CharacterControllerやRigidbody、プロジェクト固有のキャラ制御コンポーネントなど。
- **今回のプロジェクトでの役割**: 3D空間を動き回る要素がないため、今回は未使用。

### Pure C++ Struct

- **役割**: UObjectやAActorのオーバーヘッドを持たない、純粋なC++の軽量データ構造体。ガベージコレクションの管理下にないため、パフォーマンスが最優先される場合に使う。
- **Unityに例えると**: structキーワードで定義する値型 (Vector3, Quaternionなど)。
- **例**: FVector, FString, FTransform, FRandomStream。
    - 構造体の接頭辞にFを付けるのが命名規則
- **今回のプロジェクトでの役割**: FRandomStreamは、乱数生成に必要なデータを保持する「値型」として機能。

### Template Containers

- **役割**: Unreal Engineが独自に提供する汎用コンテナクラス (動的配列、マップ、セットなど)。C++標準ライブラリ(STL)
  に似ているが、UEのメモリ管理と連携するように最適化されている。
- **Unityに例えると**: List<T>, Dictionary<TKey, TValue>。
- **例**: TArray<UCard*>, TMap<FString, int32>。
    - クラスの接頭辞にTを付けるのが命名規則
- **今回のプロジェクトでの役割**: TArrayは、UDeckとUHandでカードを管理するための「動的配列」として機能。
