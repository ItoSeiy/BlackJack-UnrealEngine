#pragma once

#include "CoreMinimal.h"
#include "BlackJack/Runtime/Core/Card.h"
#include "Deck.generated.h"


UCLASS()
class BLACKJACK_API UDeck : public UObject
{
	GENERATED_BODY()

public:
	// NOTE: UFUNCTION(BlueprintCallable)
	// Unreal Engineのマクロ。ブループリントから関数を呼び出せるようにする。
	// "Callable"は、実行ピンが必要な、状態を変更する可能性がある関数であることを示す。
	UFUNCTION(BlueprintCallable)
	void InitializeDeck(int32 DeckCount = 1);

	UFUNCTION(BlueprintCallable)
	UCard* DrawCard();

	const TArray<UCard*>& GetCards() const { return Cards; }

private:
	// NOTE: UPROPERTY()
	// Unreal Engineのリフレクションシステムにプロパティを登録するマクロ。
	// これがないと、ガベージコレクションがこの変数を追跡できない。
	UPROPERTY()
	TArray<UCard*> Cards;
};
