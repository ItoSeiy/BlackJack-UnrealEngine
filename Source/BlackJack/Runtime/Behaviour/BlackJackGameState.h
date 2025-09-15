#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "BlackJackGameState.generated.h"

UENUM(BlueprintType)
enum class EBlackJackGamePhase : uint8
{
	None,
	InitialDeal, // 初期配布中
	PlayerTurn, // プレイヤーターン
	DealerTurn, // ディーラーターン
	WaitingForRestart // リスタート待ち
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnGamePhaseChanged, EBlackJackGamePhase, NewPhase);

/// <summary>
/// ゲームの状態を管理するクラス
/// </summary>
UCLASS()
class BLACKJACK_API ABlackJackGameState : public AGameStateBase
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintReadOnly, Category = "BlackJack")
	EBlackJackGamePhase CurrentGamePhase = EBlackJackGamePhase::None;

	UPROPERTY(BlueprintAssignable, Category = "BlackJack Events")
	FOnGamePhaseChanged OnGamePhaseChanged;

	UFUNCTION(BlueprintCallable, Category = "BlackJack")
	void SetGamePhase(EBlackJackGamePhase NewPhase);

	UFUNCTION(BlueprintPure, Category = "BlackJack")
	bool IsPlayerInputAllowed() const;

	UFUNCTION(BlueprintCallable, Category = "BlackJack")
	void NotifyAnimationComplete(const FName& AnimationType);

	static FString ToString(EBlackJackGamePhase Phase);
};
