#pragma once

#include "CoreMinimal.h"

namespace BlackJackConstants
{
	// Input Actions
	const FName Input_Action_Hit = TEXT("Hit");
	const FName Input_Action_Stand = TEXT("Stand");
	const FName Input_Action_Restart = TEXT("Restart");

	// Tags
	const FName Tag_DeckLocation = TEXT("DeckLocation");
	const FName Tag_PlayerHandStartLocation = TEXT("PlayerHandStartLocation");
	const FName Tag_DealerHandStartLocation = TEXT("DealerHandStartLocation");

	// Animation Types
	const FName Animation_InitialDeal = TEXT("InitialDeal");
	const FName Animation_PlayerHit = TEXT("PlayerHit");
	const FName Animation_DealerReveal = TEXT("DealerReveal");
	const FName Animation_DealerHit = TEXT("DealerHit");

	// Deck Settings
	constexpr float Deck_Reset_Threshold = 0.5f;

	// Card Values
	constexpr int32 Card_Rank_Ace = 1;
	constexpr int32 Card_Rank_Jack = 11;
	constexpr int32 Card_Rank_Queen = 12;
	constexpr int32 Card_Rank_King = 13;
	constexpr int32 Card_Value_Ace_High = 11;
	constexpr int32 Card_Value_Ace_Low = 1;
	constexpr int32 Card_Value_FaceCard = 10;

	// Game Rules
	constexpr int32 BlackJack_Target = 21;
	constexpr int32 Dealer_Stand_Threshold = 17;
}
