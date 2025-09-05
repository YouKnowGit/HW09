#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/TextBlock.h"
#include "BaseballNotificationWidget.generated.h"

/**
 * 게임 결과 알림을 표시하는 위젯
 * 승리, 무승부 등의 메시지를 플레이어에게 보여줍니다.
 */
UCLASS()
class HW09_API UBaseballNotificationWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeConstruct() override;

	// 알림 텍스트 업데이트
	UFUNCTION(BlueprintCallable, Category = "Notification")
	void UpdateNotificationText(const FText& InText);

protected:
	// UI 컴포넌트
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> TextBlock_Notification;

	// 알림 표시 시간
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Notification")
	float NotificationDisplayTime = 3.0f;

	// 타이머 핸들
	FTimerHandle NotificationTimerHandle;

	// 알림 숨기기
	UFUNCTION()
	void HideNotification();
};
