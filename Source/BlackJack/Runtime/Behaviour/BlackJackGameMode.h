#pragma once

#include "CoreMinimal.h"
#include "BlackJack/Runtime/Behaviour/BlackJackGameState.h"
#include "GameFramework/GameModeBase.h"
#include "BlackJack/Runtime/Core/Hand.h"
#include "BlackJack/Runtime/Core/Deck.h"
#include "BlackJackGameMode.generated.h"

USTRUCT(BlueprintType)
struct FDealAnimationInfo
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly)
	AActor* CardActor = nullptr;

	UPROPERTY(BlueprintReadOnly)
	FVector TargetLocation = FVector::ZeroVector;

	UPROPERTY(BlueprintReadOnly)
	bool bOnlyFaceUpRotate = false;

	UPROPERTY(BlueprintReadOnly)
	bool bFaceUp = false;
};

// NOTE: DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams
// Blueprintで2つのパラメータを持つイベントを定義するためのマクロ
// アニメーション種別を追加してBlueprint側で判別可能にする
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnDealSequenceStart,
                                             const FName&, AnimationType,
                                             const TArray<FDealAnimationInfo>&, AnimationInfos);

DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnPlayerHitAnimation,
                                               const FName&, AnimationType,
                                               bool, bIsButst,
                                               const FDealAnimationInfo&, AnimationInfo);

/// <summary>
/// ゲームのルールと状態を定義するクラス
/// </summary> 
UCLASS()
class BLACKJACK_API ABlackJackGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	void StartGame();

	void PlayerHit();

	void PlayerStand();

	UFUNCTION(BlueprintCallable, Category = "BlackJack Events")
	void InitializeGame();

	void RestartGame();

	UPROPERTY(BlueprintAssignable, Category = "BlackJack Events")
	FOnDealSequenceStart OnDealSequenceStart;

	UPROPERTY(BlueprintAssignable, Category = "BlackJack Events")
	FOnPlayerHitAnimation OnPlayerHitAnimation;

	UFUNCTION(BlueprintCallable, Category = "BlackJack")
	int32 GetDealerTotalValue() const
	{
		return DealerHand ? DealerHand->GetTotalValueExcludingFaceDown() : 0;
	}

	UFUNCTION(BlueprintCallable, Category = "BlackJack")
	int32 GetPlayerTotalValue() const
	{
		return PlayerHand ? PlayerHand->GetTotalValue() : 0;
	}

private:
	void StartDealerTurn();

	void DetermineWinner();

	UPROPERTY()
	UDeck* Deck;

	UPROPERTY()
	UHand* PlayerHand;

	UPROPERTY()
	UHand* DealerHand;

	UPROPERTY()
	TArray<AActor*> CardActorPool;

	UPROPERTY()
	TArray<AActor*> PlayerHandActors;

	UPROPERTY()
	TArray<AActor*> DealerHandActors;

	void SpawnCardActors();

	void DealInitialCards();

	void DealCardToHand();

	FDealAnimationInfo DealCard(UHand* Hand, bool bFaceUp = true);

	FDealAnimationInfo CreateCardAnimationInfo(const AActor* HandLocation, int32 CardIndex,
	                                           bool bFaceUp);

	void ClearHands();

	void CheckAndResetDeckIfNeeded();

	void ResetDeck();

	// NOTE: TSubclassOf<AActor>
	// アクターのブループリントなら何でも格納できる型
	// EditDefaultsOnly: Blueprintのクラスデフォルトのみ設定可能
	//	(クラスデフォルト: クラスのような概念, インスタンス化される前の状態)
	// Category: Detailsパネルに表示される名前 (大項目)
	UPROPERTY(EditDefaultsOnly, Category = "BlackJack Settings")
	TSubclassOf<AActor> CardBlueprint;

	UPROPERTY()
	AActor* DeckLocation;

	UPROPERTY()
	AActor* PlayerHandStartLocation;

	UPROPERTY()
	AActor* DealerHandStartLocation;

	UPROPERTY(EditDefaultsOnly, Category = "BlackJack Settings")
	float CardZOffset;

	UPROPERTY(EditDefaultsOnly, Category = "BlackJack Settings")
	FVector HandCardOffset;

	UPROPERTY(EditDefaultsOnly, Category = "BlackJack Settings", meta = (ClampMin = "1", ClampMax = "8"))
	int32 DeckCount;

	UPROPERTY()
	int32 InitialDeckSize = 0;

	UPROPERTY()
	int32 VisualDealerTotalValue = 0;

	UPROPERTY()
	int32 VisualPlayerTotalValue = 0;
};
