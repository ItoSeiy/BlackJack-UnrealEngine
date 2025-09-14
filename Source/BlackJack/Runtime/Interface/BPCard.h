#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "BPCard.generated.h"

// NOTE
// UINTERFACE: このクラスがUnreal Engineのインターフェースであることを示します。
// MinimalAPI: インターフェースを他のモジュールからもアクセス可能にするためのマクロ
// Blueprintable: C++のインターフェースをブループリントからも利用できるようにするためのマクロ
UINTERFACE(MinimalAPI, Blueprintable)
class UBPCard : public UInterface
{
	GENERATED_BODY()
};

class BLACKJACK_API IBPCard
{
	GENERATED_BODY()

public:
	// NOTE: BlueprintImplementableEvent
	// この関数はC++で実装せず、ブループリントで実装されることを示すマクロ
	UFUNCTION(BlueprintImplementableEvent, BlueprintCallable, Category = "Card Interface")
	void SetupCard(EBlackJackSuit Suit, int32 Rank);

	UFUNCTION(BlueprintImplementableEvent, BlueprintCallable, Category = "Card Interface")
	void RotateCard();

	UFUNCTION(BlueprintImplementableEvent, BlueprintCallable, Category = "Card Interface")
	void UnrotateCard();

	UFUNCTION(BlueprintImplementableEvent, BlueprintCallable, Category = "Card Interface")
	void AnimateMove(FVector TargetLocation, bool bFaceUpFlag);
};
