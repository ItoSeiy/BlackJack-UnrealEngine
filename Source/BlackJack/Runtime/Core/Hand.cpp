#include "BlackJack/Runtime/Core/Hand.h"
#include "BlackJack/BlackJack.h"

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

		if (Card->Rank == BlackJackConstants::Card_Rank_Ace)
		{
			AceCount++;
		}

		TotalValue += Card->GetValue();
	}

	// 21を超えている場合、Aceを11から1として扱う（10を引く）
	while (TotalValue > BlackJackConstants::BlackJack_Target && AceCount > 0)
	{
		TotalValue -= (BlackJackConstants::Card_Value_Ace_High - BlackJackConstants::Card_Value_Ace_Low);
		AceCount--;
	}

	return TotalValue;
}

bool UHand::IsBust() const
{
	return GetTotalValue() > BlackJackConstants::BlackJack_Target;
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
