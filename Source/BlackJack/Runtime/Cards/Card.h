#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "Card.generated.h"

UENUM(BlueprintType)
enum class EBlackjackSuit : uint8
{
	Spades,
	Hearts,
	Diamonds,
	Clubs
};

UCLASS()
class BLACKJACK_API UCard : public UObject
{
	GENERATED_BODY()

public:
	void SetValue(EBlackjackSuit Suit, int32 Rank);

	UFUNCTION(BlueprintPure)
	int32 GetValue() const;

	UPROPERTY(BlueprintReadOnly)
	int32 Rank;

	UPROPERTY(BlueprintReadOnly)
	EBlackjackSuit Suit;
};
