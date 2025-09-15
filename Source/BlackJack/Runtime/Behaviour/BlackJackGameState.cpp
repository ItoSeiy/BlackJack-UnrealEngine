#include "BlackJack/Runtime/Behaviour/BlackJackGameState.h"
#include "BlackJack/BlackJack.h"

void ABlackJackGameState::SetGamePhase(EBlackJackGamePhase NewPhase)
{
	if (CurrentGamePhase != NewPhase)
	{
		const EBlackJackGamePhase OldPhase = CurrentGamePhase;
		CurrentGamePhase = NewPhase;

		UE_LOG(LogTemp, Warning, TEXT("GameState: %d -> %d"), (int32)OldPhase, (int32)NewPhase);

		OnGamePhaseChanged.Broadcast(NewPhase);
	}
}

bool ABlackJackGameState::IsPlayerInputAllowed() const
{
	return CurrentGamePhase == EBlackJackGamePhase::PlayerTurn;
}

void ABlackJackGameState::NotifyAnimationComplete(const FName& AnimationType)
{
	if (AnimationType == BlackJackConstants::Animation_InitialDeal)
	{
		SetGamePhase(EBlackJackGamePhase::PlayerTurn);
		UE_LOG(LogTemp, Log, TEXT("Initial Deal Animation Complete"));
	}
	else if (AnimationType == BlackJackConstants::Animation_DealerHit)
	{
		SetGamePhase(EBlackJackGamePhase::WaitingForRestart);
		UE_LOG(LogTemp, Log, TEXT("Daler Animation Complete"));
	}
}
