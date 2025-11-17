#include "BlackJack/Runtime/Behaviour/BlackJackGameMode.h"
#include "BlackJack/Runtime/Behaviour/BlackJackGameState.h"
#include "BlackJack/Runtime/Core/Hand.h"
#include "BlackJack/Runtime/Core/Deck.h"
#include "BlackJack/Runtime/Interface/BPCard.h"
#include "BlackJack/BlackJack.h"
#include "Kismet/GameplayStatics.h"

void ABlackJackGameMode::PlayerHit()
{
	// NOTE: check()
	// Unreal Engineのデバッグマクロ。条件がfalseの場合、即座にクラッシュする。
	// ensure()と異なり、回復不可能な致命的エラーに使用。
	// Shipping buildでは最適化により無効化される場合がある。
	check(PlayerHand != nullptr);
	check(Deck != nullptr);

	const FDealAnimationInfo AnimInfo = DealCard(PlayerHand, true);
	const bool bIsBust = PlayerHand->IsBust();
	OnPlayerHitAnimation.Broadcast(BlackJackConstants::Animation_PlayerHit, bIsBust, AnimInfo);

	UE_LOG(LogTemp, Log, TEXT("Player Hit, Total: %d"), PlayerHand->GetTotalValue());

	if (bIsBust)
	{
		UE_LOG(LogTemp, Log, TEXT("Player Busted, Total: %d"), PlayerHand->GetTotalValue());
		DetermineWinner();
	}
}

void ABlackJackGameMode::PlayerStand()
{
	UE_LOG(LogTemp, Log, TEXT("Player Stand, Total: %d"), PlayerHand->GetTotalValue());

	if (auto* BlackJackGameState = Cast<ABlackJackGameState>(GetWorld()->GetGameState()))
	{
		BlackJackGameState->SetGamePhase(EBlackJackGamePhase::DealerTurn);
	}

	StartDealerTurn();
}

void ABlackJackGameMode::StartDealerTurn()
{
	check(DealerHand != nullptr);
	check(Deck != nullptr);

	UE_LOG(LogTemp, Log, TEXT("DealerTurn"));

	TArray<FDealAnimationInfo> AnimationInfos;

	// 最初に伏せられたカードを表向きにする
	AActor* WillFaceUpCardActor = DealerHandActors[1];
	AnimationInfos.Add({WillFaceUpCardActor, FVector::ZeroVector, true, true});
	DealerHand->ResetFaceDown();

	// ブラックジャックのルールでは、ディーラーは17以上になるまでカードを引き続ける
	while (DealerHand->GetTotalValue() < BlackJackConstants::Dealer_Stand_Threshold)
	{
		const FDealAnimationInfo AnimInfo = DealCard(DealerHand, true);
		AnimationInfos.Add(AnimInfo);

		UE_LOG(LogTemp, Log, TEXT("Dealer Hit, Total: %d"), DealerHand->GetTotalValue());
	}

	if (AnimationInfos.Num() > 0)
	{
		OnDealSequenceStart.Broadcast(BlackJackConstants::Animation_DealerHit, AnimationInfos);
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
	check(PlayerHand != nullptr);
	check(DealerHand != nullptr);

	const int32 PlayerTotal = PlayerHand->GetTotalValue();
	const int32 DealerTotal = DealerHand->GetTotalValue();

	EBlackJackGameResult Result;

	if (PlayerHand->IsBust())
	{
		Result = DealerWin;
		UE_LOG(LogTemp, Log, TEXT("Dealer Wins, Player Busted"));
	}
	else if (DealerHand->IsBust())
	{
		Result = PlayerWin;
		UE_LOG(LogTemp, Log, TEXT("Player Wins, Dealer Busted"));
	}
	else if (PlayerTotal > DealerTotal)
	{
		Result = PlayerWin;
		UE_LOG(LogTemp, Log, TEXT("Player Wins, %d vs %d"), PlayerTotal, DealerTotal);
	}
	else if (PlayerTotal < DealerTotal)
	{
		Result = DealerWin;
		UE_LOG(LogTemp, Log, TEXT("Dealer Wins, %d vs %d"), PlayerTotal, DealerTotal);
	}
	else
	{
		Result = Push;
		UE_LOG(LogTemp, Log, TEXT("Push, %d vs %d"), PlayerTotal, DealerTotal);
	}

	if (auto* BlackJackGameState = Cast<ABlackJackGameState>(GetWorld()->GetGameState()))
	{
		BlackJackGameState->SetGameResult(Result);
	}

	UE_LOG(LogTemp, Warning, TEXT("== Game Over == "));
}

void ABlackJackGameMode::InitializeGame()
{
	if (auto* BlackJackGameState = Cast<ABlackJackGameState>(GetWorld()->GetGameState()))
	{
		BlackJackGameState->SetGamePhase(EBlackJackGamePhase::InitialDeal);
	}

	StartGame();
}

void ABlackJackGameMode::RestartGame()
{
	ClearHands();

	CheckAndResetDeckIfNeeded();

	InitializeGame();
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
	Deck->InitializeDeck(DeckCount);

	InitialDeckSize = DeckCount * 52;
	UE_LOG(LogTemp, Log, TEXT("InitializeDeck: DeckCount: %d, CardCount: %d"), DeckCount, InitialDeckSize);

	PlayerHand = NewObject<UHand>(this);
	DealerHand = NewObject<UHand>(this);

	CardActorPool.Empty();
	PlayerHandActors.Empty();
	DealerHandActors.Empty();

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
	const TArray<UCard*>& DeckCards = Deck->GetCards();

	for (int32 i = 0; i < DeckCards.Num(); ++i)
	{
		const FVector Offset = FVector(0.f, 0.f, CardZOffset * i);
		const UE::Math::TVector<double> SpawnLocation = DeckLocation->GetActorLocation() + Offset;

		if (AActor* NewCardActor = GetWorld()->SpawnActor<AActor>(CardBlueprint, SpawnLocation,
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

			CardActorPool.Add(NewCardActor);
		}
	}
}

// NOTE: AddCard()はPlayerHandやDealerHandの状態を変えるため、constを付けない。
void ABlackJackGameMode::DealInitialCards()
{
	check(Deck != nullptr);
	check(PlayerHand != nullptr);
	check(DealerHand != nullptr);

	UE_LOG(LogTemp, Warning, TEXT("== Game Start Dealing Cards =="));

	DealCardToHand();

	UE_LOG(LogTemp, Log, TEXT("Player Total: %d"), PlayerHand->GetTotalValue());
	UE_LOG(LogTemp, Log, TEXT("Dealer Total: %d"), DealerHand->GetTotalValue());
}

FDealAnimationInfo ABlackJackGameMode::DealCard(UHand* Hand, const bool bFaceUp)
{
	// データ処理
	UCard* NewCard = Deck->DrawCard();

	// NOTE: ensure()
	// Unreal Engineのデバッグマクロ。条件がfalseの場合、エラーログを出力し、
	// デバッガにブレークポイントを設定する。check()と異なり、Shipping buildでは無効化され、
	// 条件がfalseでもプログラムは継続する。nullチェックなどに使用。
	if (!ensure(NewCard != nullptr))
	{
		UE_LOG(LogTemp, Error, TEXT("DrawCard()がnullptrを返しました。デッキが空の可能性があります"));
		return FDealAnimationInfo();
	}

	NewCard->BFaceUp = bFaceUp;
	Hand->AddCard(NewCard);

	// アニメーション処理
	const AActor* HandLocation = (Hand == PlayerHand) ? PlayerHandStartLocation : DealerHandStartLocation;
	const int32 CardIndex = Hand->GetCards().Num() - 1;

	const FDealAnimationInfo AnimInfo = CreateCardAnimationInfo(HandLocation, CardIndex, bFaceUp);
	if (Hand == PlayerHand)
	{
		PlayerHandActors.Add(AnimInfo.CardActor);
	}
	else if (Hand == DealerHand)
	{
		DealerHandActors.Add(AnimInfo.CardActor);
	}

	return AnimInfo;
}

FDealAnimationInfo ABlackJackGameMode::CreateCardAnimationInfo(const AActor* HandLocation,
                                                               const int32 CardIndex,
                                                               const bool bFaceUp)
{
	AActor* CardActor = CardActorPool.Pop();
	FVector TargetLocation = HandLocation->GetActorLocation() + (HandCardOffset * CardIndex);
	TargetLocation.Z += CardZOffset * CardIndex;

	return {CardActor, TargetLocation, false, bFaceUp};
}

void ABlackJackGameMode::DealCardToHand()
{
	TArray<FDealAnimationInfo> AnimationInfos;

	AnimationInfos.Add(DealCard(PlayerHand, true));
	AnimationInfos.Add(DealCard(DealerHand, true));
	AnimationInfos.Add(DealCard(PlayerHand, true));
	AnimationInfos.Add(DealCard(DealerHand, false));

	OnDealSequenceStart.Broadcast(BlackJackConstants::Animation_InitialDeal, AnimationInfos);
}

void ABlackJackGameMode::ClearHands()
{
	if (PlayerHand)
	{
		PlayerHand->ClearHand();
	}

	if (DealerHand)
	{
		DealerHand->ClearHand();
	}

	for (const auto Actor : PlayerHandActors)
	{
		Actor->Destroy();
	}

	for (const auto Actor : DealerHandActors)
	{
		Actor->Destroy();
	}

	PlayerHandActors.Empty();
	DealerHandActors.Empty();
}

void ABlackJackGameMode::CheckAndResetDeckIfNeeded()
{
	check(Deck != nullptr);

	const int32 RemainingCards = Deck->GetCards().Num();
	const float RemainingPercentage = static_cast<float>(RemainingCards) / static_cast<float>(InitialDeckSize);

	UE_LOG(LogTemp, Log, TEXT("デッキ残り: %d/%d枚 (%.1f%%)"), RemainingCards, InitialDeckSize, RemainingPercentage * 100.0f);

	if (RemainingPercentage <= BlackJackConstants::Deck_Reset_Threshold)
	{
		UE_LOG(LogTemp, Warning, TEXT("デッキが%d%%以下になったためリセットします"),
		       static_cast<int32>(BlackJackConstants::Deck_Reset_Threshold * 100));
		ResetDeck();
	}
}

void ABlackJackGameMode::ResetDeck()
{
	check(Deck != nullptr);

	// 使用済みカードアクターをデッキに戻す
	for (AActor* CardActor : PlayerHandActors)
	{
		if (CardActor)
		{
			CardActorPool.Add(CardActor);
			// カードをデッキ位置に戻す
			CardActor->SetActorLocation(DeckLocation->GetActorLocation());
		}
	}

	for (AActor* CardActor : DealerHandActors)
	{
		if (CardActor)
		{
			CardActorPool.Add(CardActor);
			// カードをデッキ位置に戻す
			CardActor->SetActorLocation(DeckLocation->GetActorLocation());
		}
	}

	// デッキをリセットしてシャッフル
	Deck->InitializeDeck(DeckCount);

	UE_LOG(LogTemp, Log, TEXT("デッキをリセットしました"));
}
