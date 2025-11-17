#include "BlackJack/Runtime/Core/Card.h"
#include "BlackJack/BlackJack.h"

// NOTE: In
// メンバ変数と引数の名前がかぶり、エラーが出るためInを付ける (UEの習慣)
void UCard::SetValue(const EBlackJackSuit InSuit, const int32 InRank)
{
	// NOTE: ->
	// C++のポインタ演算子。C#でいうドット(.)に相当。
	// ポインタを通して、そのポインタが指すオブジェクトのメンバにアクセスする際に使用。
	this->Suit = InSuit;
	this->Rank = InRank;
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
	// Jack以上 (Jack, Queen, King) は全て10として扱う
	if (Rank >= BlackJackConstants::Card_Rank_Jack)
	{
		return BlackJackConstants::Card_Value_FaceCard;
	}

	// Aceは高い値 (11) として扱う。1への調整はHand側で行う
	if (Rank == BlackJackConstants::Card_Rank_Ace)
	{
		return BlackJackConstants::Card_Value_Ace_High;
	}

	return Rank;
}
