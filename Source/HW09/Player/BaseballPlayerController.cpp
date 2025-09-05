#include "BaseballPlayerController.h"
#include "BaseballChatInput.h"
#include "BaseballGameMode.h"
#include "BaseballPlayerState.h"
#include "HW09.h"
#include "Net/UnrealNetwork.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Kismet/GameplayStatics.h"

ABaseballPlayerController::ABaseballPlayerController()
{
	bReplicates = true;
}

void ABaseballPlayerController::BeginPlay()
{
	Super::BeginPlay();

    if (IsLocalController() == false)
	{
		return;
	}
    
	// UI 모드로 설정
	FInputModeUIOnly InputModeUIOnly;
	SetInputMode(InputModeUIOnly);
	SetShowMouseCursor(true);

	// UI 위젯들 생성
	CreateChatInputWidget();
}

void ABaseballPlayerController::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(ABaseballPlayerController, NotificationText);
}

// 채팅 메시지 관리 (강의 자료 방식)
void ABaseballPlayerController::SetChatMessageString(const FString& InChatMessageString)
{
	ChatMessageString = InChatMessageString;

	PrintChatMessageString(ChatMessageString);
	if (IsLocalController() == true)
	{
		ABaseballPlayerState* BaseballPS = GetPlayerState<ABaseballPlayerState>();
		if (IsValid(BaseballPS))
		{
			FString CombinedMessageString = BaseballPS->GetPlayerInfoString() + TEXT(": ") + InChatMessageString;
			ServerRPCPrintChatMessageString(CombinedMessageString);
		}
	}
}

void ABaseballPlayerController::PrintChatMessageString(const FString& InChatMessageString)
{
	HW09FunctionLibrary::MyPrintString(this, InChatMessageString, 10.f);
}

void ABaseballPlayerController::ServerRPCPrintChatMessageString_Implementation(const FString& InChatMessageString)
{
	AGameModeBase* GM = UGameplayStatics::GetGameMode(this);
	if (IsValid(GM) == true)
	{
		ABaseballGameMode* BaseballGM = Cast<ABaseballGameMode>(GM);
		if (IsValid(BaseballGM) == true)
		{
			BaseballGM->PrintChatMessageString(this, InChatMessageString);
		}
	}
}

void ABaseballPlayerController::ClientRPCPrintChatMessageString_Implementation(const FString& InMessage)
{
	PrintChatMessageString(InMessage);
}


void ABaseballPlayerController::CreateChatInputWidget()
{
	if (IsValid(ChatInputWidgetClass))
	{
		ChatInputWidgetInstance = CreateWidget<UBaseballChatInput>(this, ChatInputWidgetClass);
		if (IsValid(ChatInputWidgetInstance))
		{
			ChatInputWidgetInstance->AddToViewport();
		}
	}
}

