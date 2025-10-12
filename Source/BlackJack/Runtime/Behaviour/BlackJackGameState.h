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

UENUM(BlueprintType)
enum EBlackJackGameResult : uint8
{
	None,
	PlayerWin,
	DealerWin,
	Push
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
	EBlackJackGamePhase CurrentGamePhase = EBlackJackGamePhase::None;

	EBlackJackGameResult CurrentGameResult = None;

	void SetGamePhase(EBlackJackGamePhase NewPhase);

	void SetGameResult(EBlackJackGameResult Result);

	bool IsPlayerInputAllowed() const;

	static FString ToString(EBlackJackGamePhase Phase);

	UPROPERTY(BlueprintAssignable, Category = "BlackJack Events")
	FOnGamePhaseChanged OnGamePhaseChanged;

	UFUNCTION(BlueprintCallable, Category = "BlackJack")
	void NotifyAnimationComplete(const FName& AnimationType, const bool bIsPlayerBust);

	UFUNCTION(BlueprintCallable, Category = "BlackJack")
	EBlackJackGamePhase GetCurrentGamePhase() const { return CurrentGamePhase; }

	UFUNCTION(BlueprintCallable, Category = "BlackJack")
	EBlackJackGameResult GetCurrentGameResult() const { return CurrentGameResult; }
};
