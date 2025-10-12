#include "BlackJack/Runtime/Behaviour/BlackJackGameState.h"
#include "BlackJack/BlackJack.h"

void ABlackJackGameState::SetGamePhase(const EBlackJackGamePhase NewPhase)
{
	if (CurrentGamePhase != NewPhase)
	{
		const EBlackJackGamePhase OldPhase = CurrentGamePhase;
		CurrentGamePhase = NewPhase;

		UE_LOG(LogTemp, Warning, TEXT("GameState: %s -> %s"), *ToString(OldPhase), *ToString(NewPhase));

		OnGamePhaseChanged.Broadcast(NewPhase);
	}
}

void ABlackJackGameState::SetGameResult(const EBlackJackGameResult Result)
{
	if (CurrentGameResult != Result)
	{
		CurrentGameResult = Result;
	}
}

bool ABlackJackGameState::IsPlayerInputAllowed() const
{
	return CurrentGamePhase == EBlackJackGamePhase::PlayerTurn;
}

void ABlackJackGameState::NotifyAnimationComplete(const FName& AnimationType, const bool bIsPlayerBust)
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
	else if (AnimationType == BlackJackConstants::Animation_PlayerHit && bIsPlayerBust)
	{
		SetGamePhase(EBlackJackGamePhase::WaitingForRestart);
		UE_LOG(LogTemp, Log, TEXT("Player Bust Animation Complete"));
	}
	else if (AnimationType == BlackJackConstants::Animation_PlayerHit)
	{
		SetGamePhase(EBlackJackGamePhase::PlayerTurn);
	}
}

FString ABlackJackGameState::ToString(const EBlackJackGamePhase Phase)
{
	switch (Phase)
	{
	case EBlackJackGamePhase::None:
		return TEXT("None");
	case EBlackJackGamePhase::InitialDeal:
		return TEXT("InitialDeal");
	case EBlackJackGamePhase::PlayerTurn:
		return TEXT("PlayerTurn");
	case EBlackJackGamePhase::DealerTurn:
		return TEXT("DealerTurn");
	case EBlackJackGamePhase::WaitingForRestart:
		return TEXT("WaitingForRestart");
	default:
		return TEXT("Unknown");
	}
}
