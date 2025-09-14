#include "BlackJack/BlackJack.h"
#include "BlackJack/Runtime/Behaviour/BlackjackGameMode.h"
#include "BlackJack/Runtime/Core/Hand.h"
#include "BlackJack/Runtime/Core/Deck.h"
#include "BlackJack/Runtime/Interface/BPCard.h"
#include "Kismet/GameplayStatics.h"

void ABlackJackGameMode::PlayerHit()
{
	if (!PlayerHand && !Deck)
	{
		UE_LOG(LogTemp, Fatal, TEXT("PlayerHandかDeckが初期化されていません"));
		return;
	}

	DealCardToHand(PlayerHand);
	UE_LOG(LogTemp, Log, TEXT("Player Hit, Total: %d"), PlayerHand->GetTotalValue());

	if (PlayerHand->IsBust())
	{
		UE_LOG(LogTemp, Log, TEXT("Player Busted, Total: %d"), PlayerHand->GetTotalValue());
		DetermineWinner();
	}
}

void ABlackJackGameMode::PlayerStand()
{
	UE_LOG(LogTemp, Log, TEXT("Player Stand, Total: %d"), PlayerHand->GetTotalValue());
	StartDealerTurn();
}

void ABlackJackGameMode::BeginPlay()
{
	// UEにおいて、ライフサイクルをオーバーライドする際には親クラスのBeginPlayを呼び出す必要がある
	Super::BeginPlay();

	StartGame();
}

void ABlackJackGameMode::StartDealerTurn()
{
	if (!DealerHand || !Deck)
	{
		UE_LOG(LogTemp, Error, TEXT("DealerHandかDeckが初期化されていません"));
		return;
	}

	UE_LOG(LogTemp, Log, TEXT("DealerTurn"));

	// ブラックジャックのルールでは、ディーラーは17以上になるまでカードを引き続ける
	while (DealerHand->GetTotalValue() < 17)
	{
		DealerHand->AddCard(Deck->DrawCard());
		UE_LOG(LogTemp, Log, TEXT("Dealer Hit, Total: %d"), DealerHand->GetTotalValue());
	}

	if (DealerHand->IsBust())
	{
		UE_LOG(LogTemp, Log, TEXT("Dealer Busted, Total: %d"), DealerHand->GetTotalValue());
	}
	else
	{
		UE_LOG(LogTemp, Log, TEXT("Dealer Stand, Total: %d"), DealerHand->GetTotalValue());
	}

	DetermineWinner();
}

void ABlackJackGameMode::DetermineWinner()
{
	if (!PlayerHand || !DealerHand)
	{
		UE_LOG(LogTemp, Error, TEXT("PlayerHandかDealerHandが初期化されていません"));
		return;
	}

	const auto PlayerTotal = PlayerHand->GetTotalValue();
	const auto DealerTotal = DealerHand->GetTotalValue();

	if (PlayerHand->IsBust())
	{
		UE_LOG(LogTemp, Log, TEXT("Dealer Wins, Player Busted"));
	}
	else if (DealerHand->IsBust())
	{
		UE_LOG(LogTemp, Log, TEXT("Player Wins, Dealer Busted"));
	}
	else if (PlayerTotal > DealerTotal)
	{
		UE_LOG(LogTemp, Log, TEXT("Player Wins, %d vs %d"), PlayerTotal, DealerTotal);
	}
	else if (PlayerTotal < DealerTotal)
	{
		UE_LOG(LogTemp, Log, TEXT("Dealer Wins, %d vs %d"), PlayerTotal, DealerTotal);
	}
	else
	{
		UE_LOG(LogTemp, Log, TEXT("Push, %d vs %d"), PlayerTotal, DealerTotal);
	}

	UE_LOG(LogTemp, Warning, TEXT("== Game Over == "));
}

void ABlackJackGameMode::StartGame()
{
	// NOTE: メモリ管理について
	// C++では明示的なメモリ管理が必要だが、Deck, PlayerHand, DealerHandはUObjectを継承しているため、
	// UEのガベージコレクションによってメモリ管理が行われるので、明示的なdeleteは不要。

	// NOTE: this
	// UEのガベージコレクションは誰かに参照されている限り、メモリから削除されない。
	// NewObjectのにthisを渡すことで、Deckの所有者をABlackJackGameModeと定義することで、
	// ABlackJackGameModeが破棄されない限り、Deckも破棄されないようにする。
	Deck = NewObject<UDeck>(this);
	Deck->InitializeDeck();

	PlayerHand = NewObject<UHand>(this);
	DealerHand = NewObject<UHand>(this);

	CardActorPool.Empty();

	TArray<AActor*> FoundActors;
	UGameplayStatics::GetAllActorsWithTag(GetWorld(), FName(BlackJackConstants::Tag_DeckLocation), FoundActors);
	if (FoundActors.Num() > 0)
	{
		DeckLocation = FoundActors[0];
	}

	FoundActors.Empty();
	UGameplayStatics::GetAllActorsWithTag(
		GetWorld(), FName(BlackJackConstants::Tag_PlayerHandStartLocation), FoundActors);
	if (FoundActors.Num() > 0)
	{
		PlayerHandStartLocation = FoundActors[0];
	}

	FoundActors.Empty();
	UGameplayStatics::GetAllActorsWithTag(
		GetWorld(), FName(BlackJackConstants::Tag_DealerHandStartLocation), FoundActors);
	if (FoundActors.Num() > 0)
	{
		DealerHandStartLocation = FoundActors[0];
	}

	if (!CardBlueprint || !DeckLocation || !PlayerHandStartLocation || !DealerHandStartLocation)
	{
		UE_LOG(LogTemp, Error,
		       TEXT("CardBlueprint, DeckLocation, PlayerHandStartLocation, DealerHandStartLocationのいずれかが設定されていません"));
		return;
	}

	SpawnCardActors();
	DealInitialCards();
}

void ABlackJackGameMode::SpawnCardActors()
{
	// // NOTE: RAII(Resource Acquisition Is Initialization)によって管理されているので、自動的にメモリが解放される
	// // 対象: TArray, FString, FVectorやstd::vectorなど
	// // 変数が宣言されたときにメモリを確保し、その変数がスコープを抜けたときに自動的にメモリを解放
	const auto& DeckCards = Deck->GetCards();

	for (int32 i = 0; i < DeckCards.Num(); ++i)
	{
		const auto Offset = FVector(0.f, 0.f, CardZOffset * i);
		const auto SpawnLocation = DeckLocation->GetActorLocation() + Offset;

		if (auto* NewCardActor = GetWorld()->SpawnActor<AActor>(CardBlueprint, SpawnLocation,
		                                                        DeckLocation->GetActorRotation()))
		{
			if (NewCardActor->GetClass()->ImplementsInterface(UBPCard::StaticClass()))
			{
				IBPCard::Execute_SetupCard(NewCardActor, DeckCards[i]->Suit, DeckCards[i]->Rank);
			}
			else
			{
				UE_LOG(LogTemp, Error, TEXT("BP_Playing_CardがIBPCardインターフェースを実装していません"));
			}

			NewCardActor->SetActorEnableCollision(false);
			CardActorPool.Add(NewCardActor);
		}
	}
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

	UE_LOG(LogTemp, Warning, TEXT("== Game Start Dealing Cards =="));

	DealCardToHand(PlayerHand);
	DealCardToHand(DealerHand);
	DealCardToHand(PlayerHand);
	DealCardToHand(DealerHand);

	UE_LOG(LogTemp, Log, TEXT("Player Total: %d"), PlayerHand->GetTotalValue());
	UE_LOG(LogTemp, Log, TEXT("Dealer Total: %d"), DealerHand->GetTotalValue());
}

void ABlackJackGameMode::DealCardToHand(UHand* TargetHand)
{
	auto* CardData = Deck->DrawCard();
	if (!CardData)
	{
		return;
	}

	TargetHand->AddCard(CardData);

	if (auto* CardToDeal = CardActorPool.Pop())
	{
		CardToDeal->SetActorEnableCollision(true);
		if (auto* PrimComp = CardToDeal->FindComponentByClass<UPrimitiveComponent>())
		{
			PrimComp->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
		}

		auto TargetLocation = FVector::ZeroVector;
		const auto CardIndex = TargetHand->GetCards().Num() - 1;

		auto Offset = HandCardOffset * CardIndex;
		Offset = FVector(Offset.X, Offset.Y, CardZOffset * CardIndex);
		UE_LOG(LogTemp, Log, TEXT("Card Index: %d"), CardIndex);

		if (TargetHand == PlayerHand)
		{
			TargetLocation = PlayerHandStartLocation->GetActorLocation() + Offset;
		}
		else if (TargetHand == DealerHand)
		{
			TargetLocation = DealerHandStartLocation->GetActorLocation() + Offset;
		}

		// インターフェース経由でアニメーションを呼び出す
		if (CardToDeal->GetClass()->ImplementsInterface(UBPCard::StaticClass()))
		{
			IBPCard::Execute_AnimateMove(CardToDeal, TargetLocation);
		}
	}
}
