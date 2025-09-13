#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "BlackJackPlayerController.generated.h"

/// <summary>
/// プレイヤーからの入力を管理するクラス
/// </summary> 
UCLASS()
class BLACKJACK_API ABlackJackPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	// NOTE: Execはコンソールコマンドとして実行できるようにするためのマクロ
	UFUNCTION(Exec)
	void Hit();

	UFUNCTION(Exec)
	void Stand();

private:
	// NOTE: 入力を設定するためのUEライフサイクル関数
	virtual void SetupInputComponent() override;
};
