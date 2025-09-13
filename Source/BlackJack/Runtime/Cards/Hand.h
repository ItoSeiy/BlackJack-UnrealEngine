#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "Card.h"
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

protected:
	UPROPERTY()
	TArray<UCard*> Cards;
};
