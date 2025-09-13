#include "BlackJack/Runtime/Cards/Card.h"

void UCard::SetValue(const EBlackjackSuit Suit, const int32 Rank)
{
	this->Suit = Suit;
	this->Rank = Rank;
}

int32 UCard::GetValue() const
{
	if (Rank >= 11)
	{
		return 10;
	}

	if (Rank == 1)
	{
		return 11;
	}

	return Rank;
}
