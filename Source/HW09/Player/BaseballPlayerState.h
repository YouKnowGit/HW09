#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "BaseballPlayerState.generated.h"

/**
 * 플레이어의 게임 상태를 관리하는 클래스
 * 시도 횟수, 플레이어 이름 등을 관리합니다.
 */
UCLASS()
class HW09_API ABaseballPlayerState : public APlayerState
{
	GENERATED_BODY()

public:
	ABaseballPlayerState();

	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;

	// 시도 횟수 관리
	UFUNCTION(BlueprintCallable, Category = "Baseball Game")
	int32 GetCurrentGuessCount() const { return CurrentGuessCount; }

	UFUNCTION(BlueprintCallable, Category = "Baseball Game")
	int32 GetMaxGuessCount() const { return MaxGuessCount; }

	UFUNCTION(BlueprintCallable, Category = "Baseball Game")
	void IncrementGuessCount() { CurrentGuessCount++; }

	UFUNCTION(BlueprintCallable, Category = "Baseball Game")
	void ResetGuessCount() { CurrentGuessCount = 0; }

	// 플레이어 정보
	UFUNCTION(BlueprintCallable, Category = "Baseball Game")
	FString GetPlayerInfoString() const;

	FString GetPlayerName() const { return PlayerNameString; }

public:
	// 플레이어 이름 (강의 자료 방식)
	UPROPERTY(Replicated)
	FString PlayerNameString;

	// 시도 횟수 (Replicated)
	UPROPERTY(Replicated)
	int32 CurrentGuessCount;

	UPROPERTY(Replicated)
	int32 MaxGuessCount;
};
