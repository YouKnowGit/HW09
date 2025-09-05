#include "BaseballGameState.h"

#include "Kismet/GameplayStatics.h"
#include "Player/BaseballPlayerController.h"

void ABaseballGameState::MulticastRPCBroadcastLoginMessage_Implementation(const FString& InNameString)
{
	if (HasAuthority() == false)
	{
		APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
		if (IsValid(PC) == true)
		{
			ABaseballPlayerController* BaseballPC = Cast<ABaseballPlayerController>(PC);
			if (IsValid(BaseballPC) == true)
			{
				FString NotificationString = InNameString + TEXT(" has joined the game.");
				BaseballPC->PrintChatMessageString(NotificationString);
			}
		}
	}
}
