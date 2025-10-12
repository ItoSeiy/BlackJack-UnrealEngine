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

	int32 GetTotalValueExcludingFaceDown() const;

	bool IsBust() const;

	const TArray<UCard*>& GetCards() const { return Cards; }

	void ResetFaceDown();

	void ClearHand() { Cards.Empty(); }

private:
	int32 GetTotalValueInternal(bool bExcludeFaceDown) const;

	UPROPERTY()
	TArray<UCard*> Cards;
};
