#pragma once

#include "CoreMinimal.h"
#include "BlackJack/Runtime/Core/Card.h"
#include "Hand.generated.h"

UCLASS()
class BLACKJACK_API UHand : public UObject
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable)
	void AddCard(UCard* NewCard);

	UFUNCTION(BlueprintCallable)
	int32 GetTotalValue() const;

	UFUNCTION(BlueprintCallable)
	bool IsBust() const;

	const TArray<UCard*>& GetCards() const { return Cards; }

	void ClearHand() { Cards.Empty(); }

private:
	UPROPERTY()
	TArray<UCard*> Cards;
};
