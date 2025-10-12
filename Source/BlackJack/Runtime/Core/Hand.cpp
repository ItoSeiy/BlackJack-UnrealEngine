#include "BlackJack/Runtime/Core/Hand.h"

void UHand::AddCard(UCard* NewCard)
{
	if (NewCard)
	{
		Cards.Add(NewCard);
	}
}

int32 UHand::GetTotalValue() const
{
	return GetTotalValueInternal(false);
}

int32 UHand::GetTotalValueExcludingFaceDown() const
{
	return GetTotalValueInternal(true);
}

int32 UHand::GetTotalValueInternal(const bool bExcludeFaceDown) const
{
	int32 TotalValue = 0;
	int32 AceCount = 0;

	// NOTE: const auto&
	// & (参照): ループのたびに要素をコピーせず、元の要素を直接参照するため高速。
	// auto (型推論): コンパイラが自動で型を判断する。
	// const (定数): ループ内で要素の値を変更できない。
	// C#のforeach (var item in collection) に似ている。
	for (const auto& Card : Cards)
	{
		if (!Card || (bExcludeFaceDown && !Card->BFaceUp))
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

void UHand::ResetFaceDown()
{
	for (auto* Card : Cards)
	{
		if (Card)
		{
			Card->BFaceUp = true;
		}
	}
}
