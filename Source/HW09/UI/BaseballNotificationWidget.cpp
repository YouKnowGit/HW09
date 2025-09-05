#include "BaseballNotificationWidget.h"
#include "Components/TextBlock.h"
#include "Engine/World.h"

void UBaseballNotificationWidget::NativeConstruct()
{
	Super::NativeConstruct();

	// 초기에는 숨김
	SetVisibility(ESlateVisibility::Hidden);
}

void UBaseballNotificationWidget::UpdateNotificationText(const FText& InText)
{
	if (IsValid(TextBlock_Notification))
	{
		TextBlock_Notification->SetText(InText);
	}

	// 알림 표시
	SetVisibility(ESlateVisibility::Visible);

	// 기존 타이머 클리어
	if (GetWorld())
	{
		GetWorld()->GetTimerManager().ClearTimer(NotificationTimerHandle);
		
		// 일정 시간 후 자동 숨김
		GetWorld()->GetTimerManager().SetTimer(
			NotificationTimerHandle,
			this,
			&UBaseballNotificationWidget::HideNotification,
			NotificationDisplayTime,
			false
		);
	}
}

void UBaseballNotificationWidget::HideNotification()
{
	SetVisibility(ESlateVisibility::Hidden);
}
