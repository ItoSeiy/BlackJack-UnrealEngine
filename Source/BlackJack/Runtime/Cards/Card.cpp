#include "BlackJack/Runtime/Cards/Card.h"

void UCard::SetValue(const EBlackjackSuit Suit, const int32 Rank)
{
	// NOTE: ->
	// C++のポインタ演算子。C#でいうドット(.)に相当。
	// ポインタを通して、そのポインタが指すオブジェクトのメンバにアクセスする際に使用。
	this->Suit = Suit;
	this->Rank = Rank;
}

// NOTE: ::
// C++のスコープ解決演算子。名前の衝突を防ぐために、メンバ関数がどのクラスに属するかを明示する。
// Unityのクラス名.メンバ名（例：Random.Range）に似ているが、::はインスタンスではなくクラスそのものに使う。
// (例: UCard::GetValue())

// NOTE: const
// この関数が、クラスのメンバ変数の値を変更しないことを保証するキーワード。
// コンパイラが変更を検知するとエラーを出すため、安全性が高まる。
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
