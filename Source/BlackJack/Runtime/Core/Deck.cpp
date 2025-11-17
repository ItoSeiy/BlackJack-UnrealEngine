#include "BlackJack/Runtime/Core/Deck.h"
#include "Algo/RandomShuffle.h"

void UDeck::InitializeDeck(const int32 DeckCount)
{
	Cards.Empty();

	for (int32 DeckIndex = 0; DeckIndex < DeckCount; ++DeckIndex)
	{
		for (int32 Suit = 0; Suit < 4; ++Suit)
		{
			// NOTE: ++Suit
			// 前置インクリメント。変数の値を1増やしてからその値を返す。
			// 後置インクリメント(Suit++)と異なり、一時的なコピーが不要なため、
			// 特に複雑なオブジェクトを扱う場合にわずかに高速。
			for (int32 Rank = 1; Rank <= 13; ++Rank)
			{
				// NOTE: UCard*
				// ポインタ。C#の参照型に相当するが、メモリ上のアドレスを明示的に扱う。
				// NewObject<UCard>(this);と記述することで、ガベージコレクションの管理下に置かれ、
				// メモリリークを防ぐ。thisをOuterとして渡すことで、Deckが所有者となり、
				// Deckが破棄されるまでカードもGCで保護される。
				UCard* NewCard = NewObject<UCard>(this);

				NewCard->SetValue(static_cast<EBlackJackSuit>(Suit), Rank);
				Cards.Add(NewCard);
			}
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
