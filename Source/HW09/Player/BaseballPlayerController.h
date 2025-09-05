#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "BaseballPlayerController.generated.h"

class UUserWidget;
class UBaseballChatInput;
class ABaseballPlayerState;

/**
 * 플레이어 컨트롤러
 * 채팅 입력과 UI 관리를 담당합니다.
 */
UCLASS()
class HW09_API ABaseballPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	ABaseballPlayerController();

	virtual void BeginPlay() override;
	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;

	// 채팅 메시지 관리 (강의 자료 방식)
	void SetChatMessageString(const FString& InChatMessageString);
	void PrintChatMessageString(const FString& InChatMessageString);

	// RPC 함수들
	UFUNCTION(Server, Reliable, BlueprintCallable, Category = "Baseball Game")
	void ServerRPCPrintChatMessageString(const FString& InChatMessageString);

	UFUNCTION(Client, Reliable, BlueprintCallable, Category = "Baseball Game")
	void ClientRPCPrintChatMessageString(const FString& InMessage);


protected:
	// UI 위젯 클래스들
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "UI")
	TSubclassOf<UBaseballChatInput> ChatInputWidgetClass;

	// UI 위젯 인스턴스들
	UPROPERTY()
	TObjectPtr<UBaseballChatInput> ChatInputWidgetInstance;

public:
	// 알림 텍스트 (Replicated)
	UPROPERTY(Replicated, BlueprintReadOnly, Category = "UI")
	FText NotificationText;

	// 채팅 메시지 (강의 자료 방식)
	FString ChatMessageString;

	// UI 생성 함수들
	void CreateChatInputWidget();
};
