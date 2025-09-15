#pragma once

#include "CoreMinimal.h"
#include "BlackJack/Runtime/Core/Card.h"
#include "Hand.generated.h"

UCLASS()
class BLACKJACK_API UHand : public UObject
{
	GENERATED_BODY()

public:
	void AddCard(UCard* NewCard);

	int32 GetTotalValue() const;

	bool IsBust() const;

	const TArray<UCard*>& GetCards() const { return Cards; }

	void ClearHand() { Cards.Empty(); }

private:
	UPROPERTY()
	TArray<UCard*> Cards;
};
