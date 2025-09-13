#pragma once
// NOTE: #pragma once
// ヘッダーファイルの多重インクルードを防止するためのC++のプリプロセッサ命令。
// UnityではC#が自動で行うため意識する必要はないが、C++では必須。

#include "CoreMinimal.h"
#include "Card.generated.h"

// NOTE: UENUM()
// Unreal Engineのリフレクションシステムに列挙型を登録するマクロ。
// ブループリントから利用可能にするために必要。
UENUM(BlueprintType)
enum class EBlackJackSuit : uint8
{
	Spades,
	Hearts,
	Diamonds,
	Clubs
};

// NOTE: UCLASS()
// Unreal Engineのリフレクションシステムを有効にするためのマクロ。
// UObjectやAActorを継承したクラスに必須。
// これにより、クラスがエンジンと連携できるようになる。
// (例: ブループリントでの使用、シリアライズ、ガベージコレクション)
// Unityでいうと、MonoBehaviourやScriptableObjectを継承したクラスが自動的に
// Unityのシステムに組み込まれるのと同様の役割。
UCLASS()
class BLACKJACK_API UCard : public UObject
{
	// NOTE: GENERATED_BODY()
	// Unreal Engineのビルドツールがクラスに必要な定型コードを自動生成する場所。
	// UObjectやAActorの派生クラスには必須。
	// Unityでいうと、MonoBehaviourの裏側で、Start()やUpdate()などのライフサイクル関数を
	// 自動で呼び出すための処理が書かれているようなもの。
	GENERATED_BODY()

public:
	void SetValue(EBlackJackSuit InSuit, int32 InRank);

	// NOTE: UFUNCTION(BlueprintPure)
	// Unreal Engineのマクロ。ブループリントから関数を呼び出せるようにする。
	// "Pure"は、実行ピンがなく、そのクラスの状態を変更しない（const）関数であることを示す。
	UFUNCTION(BlueprintPure)
	int32 GetValue() const;

	// NOTE: UPROPERTY(BlueprintReadOnly)
	// Unreal Engineのリフレクションシステムにプロパティを登録するマクロ。
	// "BlueprintReadOnly"は、ブループリントから値の読み取りのみを許可する。
	UPROPERTY(BlueprintReadOnly)
	int32 Rank;

	UPROPERTY(BlueprintReadOnly)
	EBlackJackSuit Suit;
};
