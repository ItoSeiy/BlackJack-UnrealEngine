#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "BlackJack/Runtime/Core/Hand.h"
#include "BlackJack/Runtime/Core/Deck.h"
#include "BlackJackGameMode.generated.h"

/// <summary>
/// ゲームのルールと状態を定義するクラス
/// </summary> 
UCLASS()
class BLACKJACK_API ABlackJackGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	// NOTE: Execはコンソールコマンドとして実行できるようにするためのマクロ
	UFUNCTION(Exec)
	void StartGame();

	UFUNCTION(BlueprintCallable)
	void PlayerHit();

	UFUNCTION(BlueprintCallable)
	void PlayerStand();

private:
	// NOTE: UnityのStart()に相当
	virtual void BeginPlay() override;

	void StartDealerTurn();

	void DetermineWinner();

	UPROPERTY()
	UDeck* Deck;

	UPROPERTY()
	UHand* PlayerHand;

	UPROPERTY()
	UHand* DealerHand;

	void DealInitialCards();
};
