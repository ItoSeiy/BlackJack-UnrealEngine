#pragma once

#include "CoreMinimal.h"

namespace BlackJackConstants
{
	// Input Actions
	const FName Input_Action_Hit = TEXT("Hit");
	const FName Input_Action_Stand = TEXT("Stand");

	// Tags
	const FName Tag_DeckLocation = TEXT("DeckLocation");
	const FName Tag_PlayerHandStartLocation = TEXT("PlayerHandStartLocation");
	const FName Tag_DealerHandStartLocation = TEXT("DealerHandStartLocation");

	// Animation Types - アニメーション種別
	const FName Animation_InitialDeal = TEXT("InitialDeal");
	const FName Animation_PlayerHit = TEXT("PlayerHit");
	const FName Animation_DealerReveal = TEXT("DealerReveal");
	const FName Animation_DealerHit = TEXT("DealerHit");
}
