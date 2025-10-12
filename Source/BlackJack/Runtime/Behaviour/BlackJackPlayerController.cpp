#include "BlackJack/Runtime/Behaviour/BlackJackPlayerController.h"

#include "BlackjackGameMode.h"
#include "BlackJackGameState.h"
#include "BlackJack/BlackJack.h"
#include "Kismet/GameplayStatics.h"

void ABlackJackPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	// InputComponentに"Hit"という名前のアクションをバインドする
	// IE_Released: キーが離された瞬間にイベントが発火する
	// this: 現在のインスタンスを指すポインタ
	// &ABlackJackPlayerController::Hit: イベントが発火したときに呼び出される関数,
	//	&は関数ポインタを取得するための演算子, どのクラスの関数かを指定するためにポインタを使う
	InputComponent->BindAction(BlackJackConstants::Input_Action_Hit, IE_Released, this,
	                           &ABlackJackPlayerController::Hit);

	InputComponent->BindAction(BlackJackConstants::Input_Action_Stand, IE_Released, this,
	                           &ABlackJackPlayerController::Stand);

	InputComponent->BindAction(BlackJackConstants::Input_Action_Restart, IE_Released, this,
	                           &ABlackJackPlayerController::Restart);
}

void ABlackJackPlayerController::Hit()
{
	auto* GameState = Cast<ABlackJackGameState>(GetWorld()->GetGameState());

	if (!GameState || !GameState->IsPlayerInputAllowed())
	{
		UE_LOG(LogTemp, Warning, TEXT("入力無効中 - 現在のステート: %s"),
		       GameState ? *ABlackJackGameState::ToString(GameState->CurrentGamePhase) : TEXT("NULL"));
		return;
	}

	GameState->SetGamePhase(EBlackJackGamePhase::None);

	auto* GameMode = Cast<ABlackJackGameMode>(UGameplayStatics::GetGameMode(this));

	if (!GameMode)
	{
		UE_LOG(LogTemp, Error, TEXT("GameModeが取得できません"));
		return;
	}

	GameMode->PlayerHit();
}

void ABlackJackPlayerController::Stand()
{
	if (auto* GameState = Cast<ABlackJackGameState>(
		GetWorld()->GetGameState()); !GameState || !GameState->IsPlayerInputAllowed())
	{
		UE_LOG(LogTemp, Warning, TEXT("入力無効中 - 現在のステート: %s"),
		       GameState ? *ABlackJackGameState::ToString(GameState->CurrentGamePhase) : TEXT("NULL"));
		return;
	}

	auto* GameMode = Cast<ABlackJackGameMode>(UGameplayStatics::GetGameMode(this));

	if (!GameMode)
	{
		UE_LOG(LogTemp, Error, TEXT("GameModeが取得できません"));
		return;
	}

	GameMode->PlayerStand();
}

void ABlackJackPlayerController::Restart()
{
	if (const auto* GameState = Cast<ABlackJackGameState>(GetWorld()->GetGameState());
		!GameState || GameState->CurrentGamePhase != EBlackJackGamePhase::WaitingForRestart)
	{
		UE_LOG(LogTemp, Warning, TEXT("入力無効中 - 現在のステート: %s"),
		       GameState ? *ABlackJackGameState::ToString(GameState->CurrentGamePhase) : TEXT("NULL"));
		return;
	}

	auto* GameMode = Cast<ABlackJackGameMode>(UGameplayStatics::GetGameMode(this));

	if (!GameMode)
	{
		UE_LOG(LogTemp, Error, TEXT("GameModeが取得できません"));
		return;
	}

	GameMode->RestartGame();
}
