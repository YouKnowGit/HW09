#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "BaseballGameMode.generated.h"

class ABaseballPlayerController;
class ABaseballPlayerState;
class ABaseballGameState;

/**
 * 숫자 야구 게임의 메인 게임모드
 * 서버에서 게임 로직을 관리하고 판정을 수행합니다.
 */
UCLASS()
class HW09_API ABaseballGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	ABaseballGameMode();

	virtual void BeginPlay() override;
	virtual void OnPostLogin(AController* NewPlayer) override;

	// 숫자 야구 게임 로직
	FString GenerateSecretNumber();
	bool IsGuessNumberString(const FString& InNumberString);
	FString JudgeResult(const FString& InSecretNumberString, const FString& InGuessNumberString);
	
	// 게임 관리 (강의 자료 방식)
	void PrintChatMessageString(ABaseballPlayerController* InChattingPlayerController, const FString& InChatMessageString);
	void IncreaseGuessCount(ABaseballPlayerController* InChattingPlayerController);
	void JudgeGame(ABaseballPlayerController* InChattingPlayerController, int InStrikeCount);
	void ResetGame();

protected:
	// 게임 상태
	FString SecretNumberString;
	TArray<TObjectPtr<ABaseballPlayerController>> AllPlayerControllers;
};
