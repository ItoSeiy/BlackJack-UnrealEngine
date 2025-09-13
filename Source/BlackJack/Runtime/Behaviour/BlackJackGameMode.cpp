#include "BlackJack/Runtime/Behaviour/BlackjackGameMode.h"
#include "BlackJack/Runtime/Core/Hand.h"
#include "BlackJack/Runtime/Core/Deck.h"

void ABlackJackGameMode::PlayerHit()
{
	if (!PlayerHand && !Deck)
	{
		return;
	}

	PlayerHand->AddCard(Deck->DrawCard());
	UE_LOG(LogTemp, Log, TEXT("Player Hit, Total: %d"), PlayerHand->GetTotalValue());

	if (PlayerHand->IsBust())
	{
		UE_LOG(LogTemp, Log, TEXT("Player Busted."));
		// TODO: ゲーム終了処理
	}
}

void ABlackJackGameMode::PlayerStand()
{
	UE_LOG(LogTemp, Log, TEXT("Player Stand, Total: %d"), PlayerHand->GetTotalValue());
	// TODO: ディーラーのターン
}

void ABlackJackGameMode::BeginPlay()
{
	// UEにおいて、ライフサイクルをオーバーライドする際には親クラスのBeginPlayを呼び出す必要がある
	Super::BeginPlay();

	StartGame();
}

void ABlackJackGameMode::StartGame()
{
	// デッキと手札の初期化
	// NOTE: this
	// UEのガベージコレクションは誰かに参照されている限り、メモリから削除されない。
	// NewObjectのにthisを渡すことで、Deckの所有者をABlackJackGameModeと定義することで、
	// ABlackJackGameModeが破棄されない限り、Deckも破棄されないようにする。
	Deck = NewObject<UDeck>(this);
	PlayerHand = NewObject<UHand>(this);
	DealerHand = NewObject<UHand>(this);

	if (Deck)
	{
		Deck->InitializeDeck();
	}

	DealInitialCards();
}

// NOTE: AddCard()はPlayerHandやDealerHandの状態を変えるため、constを付けない。
void ABlackJackGameMode::DealInitialCards()
{
	if (!Deck || !PlayerHand || !DealerHand)
	{
		// NOTE: UE_LOG
		// 第一引数 CategoryName: カテゴライズができる。エンジンで用意されているものもあれば、自分で定義も可能
		// 第二引数 Verbosity: ログの重要度。
		//	Fatal: 致命的なエラー。こちらはassertと同様の扱いになります。プログラムにブレークがかかる。
		//	Error: エラー。OutputLogウィンドウには赤色で表示される。
		//	Warning: 警告。OutputLogウィンドウには黄色で表示される。
		//	Display / Log / Verbose / VeryVorbose: ログ。後のものほど詳細なログとして扱う。
		// 第三引数 Format: 出力する文字列
		//	TEXT(...) C++の文字列をUEが使用するTCHAR形式に変換するためのマクロ
		//  フォーマットの指定も可能 (例: TEXT("Score: %d"), Score)

		UE_LOG(LogTemp, Error, TEXT("Deck, PlayerHand, DealerHandいずれかが初期化されていません"));
		return;
	}

	PlayerHand->AddCard(Deck->DrawCard());
	DealerHand->AddCard(Deck->DrawCard());
	PlayerHand->AddCard(Deck->DrawCard());
	DealerHand->AddCard(Deck->DrawCard());

	UE_LOG(LogTemp, Warning, TEXT("Player Total: %d"), PlayerHand->GetTotalValue());
	UE_LOG(LogTemp, Warning, TEXT("Dealer Total: %d"), DealerHand->GetTotalValue());
}
