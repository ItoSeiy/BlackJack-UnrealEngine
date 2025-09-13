#include "BlackJack/Runtime/Cards/Hand.h"

void UHand::AddCard(UCard* NewCard)
{
	if (NewCard)
	{
		Cards.Add(NewCard);
	}
}

int32 UHand::GetTotalValue() const
{
	int32 TotalValue = 0;
	int32 AceCount = 0;

	for (const auto& Card : Cards)
	{
		if (!Card)
		{
			continue;
		}

		if (Card->Rank == 1)
		{
			AceCount++;
		}

		TotalValue += Card->GetValue();
	}

	while (TotalValue > 21 && AceCount > 0)
	{
		TotalValue -= 10;
		AceCount--;
	}

	return TotalValue;
}

bool UHand::IsBust() const
{
	return GetTotalValue() > 21;
}
