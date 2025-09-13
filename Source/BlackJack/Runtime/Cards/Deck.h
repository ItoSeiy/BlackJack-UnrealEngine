#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "BlackJack/Runtime/Cards/Card.h"
#include "Deck.generated.h"


UCLASS()
class BLACKJACK_API UDeck : public UObject
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable)
	void InitializeDeck();

	UFUNCTION(BlueprintCallable)
	UCard* DrawCard();

private:
	UPROPERTY()
	TArray<UCard*> Cards;
};
