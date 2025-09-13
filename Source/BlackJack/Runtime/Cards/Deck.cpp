#include "BlackJack/Runtime/Cards/Deck.h"
#include "Algo/RandomShuffle.h"

void UDeck::InitializeDeck()
{
	Cards.Empty();

	for (int32 Suit = 0; Suit < 4; ++Suit)
	{
		for (int32 Rank = 1; Rank <= 13; ++Rank)
		{
			UCard* NewCard = NewObject<UCard>();

			NewCard->SetValue(static_cast<EBlackjackSuit>(Suit), Rank);
			Cards.Add(NewCard);
		}
	}

	Algo::RandomShuffle(Cards);
}

UCard* UDeck::DrawCard()
{
	if (Cards.Num() > 0)
	{
		return Cards.Pop();
	}

	return nullptr;
}
