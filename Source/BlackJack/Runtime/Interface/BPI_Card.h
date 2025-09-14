#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "BPI_Card.generated.h"

UINTERFACE(MinimalAPI, Blueprintable)
class UBPI_Card : public UInterface
{
	GENERATED_BODY()
};

class BLACKJACK_API IBPI_Card
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintImplementableEvent, BlueprintCallable, Category = "Card Interface")
	void SetupCard(EBlackJackSuit Suit, int32 Rank);

	UFUNCTION(BlueprintImplementableEvent, BlueprintCallable, Category = "Card Interface")
	void RotateCard();

	UFUNCTION(BlueprintImplementableEvent, BlueprintCallable, Category = "Card Interface")
	void UnrotateCard();
};
