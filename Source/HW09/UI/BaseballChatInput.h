#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/EditableTextBox.h"
#include "BaseballChatInput.generated.h"

/**
 * 숫자 야구 게임용 채팅 입력 위젯
 * 플레이어가 숫자를 입력할 수 있는 UI입니다.
 */
UCLASS()
class HW09_API UBaseballChatInput : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

protected:
	// UI 컴포넌트
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UEditableTextBox> EditableTextBox_ChatInput;

	// 이벤트 핸들러
	UFUNCTION()
	void OnChatInputTextCommitted(const FText& Text, ETextCommit::Type CommitMethod);

	// 입력 검증
	bool IsValidNumberInput(const FString& InInput) const;
};
