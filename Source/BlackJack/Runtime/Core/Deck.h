#pragma once

#include "CoreMinimal.h"
#include "BlackJack/Runtime/Core/Card.h"
#include "Deck.generated.h"


UCLASS()
class BLACKJACK_API UDeck : public UObject
{
	GENERATED_BODY()

public:
	void InitializeDeck(int32 DeckCount = 1);

	UCard* DrawCard();

	const TArray<UCard*>& GetCards() const { return Cards; }

private:
	// NOTE: UPROPERTY()
	// Unreal Engineのリフレクションシステムにプロパティを登録するマクロ。
	// これがないと、ガベージコレクションがこの変数を追跡できない。
	UPROPERTY()
	TArray<UCard*> Cards;
};
