#include "BaseballGameMode.h"
#include "BaseballPlayerController.h"
#include "BaseballPlayerState.h"
#include "BaseballGameState.h"
#include "EngineUtils.h"
#include "Kismet/KismetSystemLibrary.h"

ABaseballGameMode::ABaseballGameMode()
{
	// PlayerController와 PlayerState 클래스 설정
	PlayerControllerClass = ABaseballPlayerController::StaticClass();
	PlayerStateClass = ABaseballPlayerState::StaticClass();
	GameStateClass = ABaseballGameState::StaticClass();
}

void ABaseballGameMode::BeginPlay()
{
	Super::BeginPlay();
	
	// 게임 시작 시 정답 숫자 생성
	SecretNumberString = GenerateSecretNumber();
	UE_LOG(LogTemp, Warning, TEXT("Secret Number: %s"), *SecretNumberString);
}

void ABaseballGameMode::OnPostLogin(AController* NewPlayer)
{
	Super::OnPostLogin(NewPlayer);

	ABaseballPlayerController* BaseballPC = Cast<ABaseballPlayerController>(NewPlayer);
	if (IsValid(BaseballPC))
	{
		BaseballPC->NotificationText = FText::FromString(TEXT("Connected to the game server."));
		
		AllPlayerControllers.Add(BaseballPC);

		ABaseballPlayerState* BaseballPS = BaseballPC->GetPlayerState<ABaseballPlayerState>();
		if (IsValid(BaseballPS))
		{
			BaseballPS->PlayerNameString = TEXT("Player") + FString::FromInt(AllPlayerControllers.Num());
		}

		ABaseballGameState* BaseballGameState = GetGameState<ABaseballGameState>();
		if (IsValid(BaseballGameState) == true)
		{
			BaseballGameState->MulticastRPCBroadcastLoginMessage(BaseballPS->PlayerNameString);
		}
	}
}

FString ABaseballGameMode::GenerateSecretNumber()
{
	TArray<int32> Numbers;
	for (int32 i = 1; i <= 9; ++i)
	{
		Numbers.Add(i);
	}

	// 시드 초기화
	FMath::RandInit(FDateTime::Now().GetTicks());
	
	FString Result;
	for (int32 i = 0; i < 3; ++i)
	{
		int32 Index = FMath::RandRange(0, Numbers.Num() - 1);
		Result.Append(FString::FromInt(Numbers[Index]));
		Numbers.RemoveAt(Index);
	}

	return Result;
}

bool ABaseballGameMode::IsGuessNumberString(const FString& InNumberString)
{
	// 3자리인지 확인
	if (InNumberString.Len() != 3)
	{
		return false;
	}

	// 각 문자가 숫자인지, 0이 아닌지 확인
	TSet<TCHAR> UniqueDigits;
	for (TCHAR C : InNumberString)
	{
		if (!FChar::IsDigit(C) || C == '0')
		{
			return false;
		}
		
		// 중복 확인
		if (UniqueDigits.Contains(C))
		{
			return false;
		}
		UniqueDigits.Add(C);
	}

	return true;
}

FString ABaseballGameMode::JudgeResult(const FString& InSecretNumberString, const FString& InGuessNumberString)
{
	int32 StrikeCount = 0;
	int32 BallCount = 0;

	for (int32 i = 0; i < 3; ++i)
	{
		if (InSecretNumberString[i] == InGuessNumberString[i])
		{
			StrikeCount++;
		}
		else
		{
			FString PlayerGuessChar = FString::Printf(TEXT("%c"), InGuessNumberString[i]);
			if (InSecretNumberString.Contains(PlayerGuessChar))
			{
				BallCount++;
			}
		}
	}

	if (StrikeCount == 0 && BallCount == 0)
	{
		return TEXT("OUT");
	}

	return FString::Printf(TEXT("%dS%dB"), StrikeCount, BallCount);
}

void ABaseballGameMode::PrintChatMessageString(ABaseballPlayerController* InChattingPlayerController, const FString& InChatMessageString)
{
	FString ChatMessageString = InChatMessageString;
	int Index = InChatMessageString.Len() - 3;
	FString GuessNumberString = InChatMessageString.RightChop(Index);
	
	if (IsGuessNumberString(GuessNumberString) == true)
	{
		FString JudgeResultString = JudgeResult(SecretNumberString, GuessNumberString);
		
		IncreaseGuessCount(InChattingPlayerController);
		
		for (TActorIterator<ABaseballPlayerController> It(GetWorld()); It; ++It)
		{
			ABaseballPlayerController* BaseballPlayerController = *It;
			if (IsValid(BaseballPlayerController) == true)
			{
				FString CombinedMessageString = InChatMessageString + TEXT(" -> ") + JudgeResultString;
				BaseballPlayerController->ClientRPCPrintChatMessageString(CombinedMessageString);
				
				int32 StrikeCount = FCString::Atoi(*JudgeResultString.Left(1));
				JudgeGame(InChattingPlayerController, StrikeCount);
			}
		}
	}
	else
	{
		for (TActorIterator<ABaseballPlayerController> It(GetWorld()); It; ++It)
		{
			ABaseballPlayerController* BaseballPlayerController = *It;
			if (IsValid(BaseballPlayerController) == true)
			{
				BaseballPlayerController->ClientRPCPrintChatMessageString(InChatMessageString);
			}
		}
	}
}

void ABaseballGameMode::IncreaseGuessCount(ABaseballPlayerController* InChattingPlayerController)
{
	ABaseballPlayerState* BaseballPS = InChattingPlayerController->GetPlayerState<ABaseballPlayerState>();
	if (IsValid(BaseballPS))
	{
		BaseballPS->IncrementGuessCount();
	}
}

void ABaseballGameMode::JudgeGame(ABaseballPlayerController* InChattingPlayerController, int InStrikeCount)
{
	if (3 == InStrikeCount)
	{
		ABaseballPlayerState* CXPS = InChattingPlayerController->GetPlayerState<ABaseballPlayerState>();
		for (const auto& CXPlayerController : AllPlayerControllers)
		{
			if (IsValid(CXPS) == true)
			{
				FString CombinedMessageString = CXPS->PlayerNameString + TEXT(" has won the game.");
				CXPlayerController->NotificationText = FText::FromString(CombinedMessageString);

				ResetGame();
			}
		}
	}
	else
	{
		bool bIsDraw = true;
		for (const auto& CXPlayerController : AllPlayerControllers)
		{
			ABaseballPlayerState* CXPS = CXPlayerController->GetPlayerState<ABaseballPlayerState>();
			if (IsValid(CXPS) == true)
			{
				if (CXPS->CurrentGuessCount < CXPS->MaxGuessCount)
				{
					bIsDraw = false;
					break;
				}
			}
		}

		if (true == bIsDraw)
		{
			for (const auto& CXPlayerController : AllPlayerControllers)
			{
				CXPlayerController->NotificationText = FText::FromString(TEXT("Draw..."));

				ResetGame();
			}
		}
	}
}

void ABaseballGameMode::ResetGame()
{
	SecretNumberString = GenerateSecretNumber();

	for (const auto& CXPlayerController : AllPlayerControllers)
	{
		ABaseballPlayerState* CXPS = CXPlayerController->GetPlayerState<ABaseballPlayerState>();
		if (IsValid(CXPS) == true)
		{
			CXPS->CurrentGuessCount = 0;
		}
	}
}
