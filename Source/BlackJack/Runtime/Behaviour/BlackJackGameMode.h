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

	UPROPERTY()
	TArray<AActor*> CardActorPool;

	void SpawnCardActors();

	void DealInitialCards();

	void DealCardToHand(UHand* TargetHand);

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
};
