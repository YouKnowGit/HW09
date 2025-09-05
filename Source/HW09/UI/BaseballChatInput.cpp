#include "BaseballChatInput.h"
#include "BaseballPlayerController.h"
#include "Components/EditableTextBox.h"

void UBaseballChatInput::NativeConstruct()
{
	Super::NativeConstruct();

	// 입력 이벤트 바인딩
	if (IsValid(EditableTextBox_ChatInput))
	{
		if (!EditableTextBox_ChatInput->OnTextCommitted.IsAlreadyBound(this, &ThisClass::OnChatInputTextCommitted))
		{
			EditableTextBox_ChatInput->OnTextCommitted.AddDynamic(this, &ThisClass::OnChatInputTextCommitted);
		}
	}
}

void UBaseballChatInput::NativeDestruct()
{
	Super::NativeDestruct();

	// 이벤트 언바인딩
	if (IsValid(EditableTextBox_ChatInput))
	{
		if (EditableTextBox_ChatInput->OnTextCommitted.IsAlreadyBound(this, &ThisClass::OnChatInputTextCommitted))
		{
			EditableTextBox_ChatInput->OnTextCommitted.RemoveDynamic(this, &ThisClass::OnChatInputTextCommitted);
		}
	}
}

void UBaseballChatInput::OnChatInputTextCommitted(const FText& Text, ETextCommit::Type CommitMethod)
{
	if (CommitMethod == ETextCommit::OnEnter)
	{
		APlayerController* OwningPlayerController = GetOwningPlayer();
		if (IsValid(OwningPlayerController) == true)
		{
			ABaseballPlayerController* OwningBaseballPlayerController = Cast<ABaseballPlayerController>(OwningPlayerController);
			if (IsValid(OwningBaseballPlayerController) == true)
			{
				OwningBaseballPlayerController->SetChatMessageString(Text.ToString());

				EditableTextBox_ChatInput->SetText(FText());
			}
		}
	}
}

bool UBaseballChatInput::IsValidNumberInput(const FString& InInput) const
{
	// 3자리 숫자인지 확인
	if (InInput.Len() != 3)
	{
		return false;
	}

	// 각 문자가 1-9 숫자인지 확인
	for (TCHAR C : InInput)
	{
		if (!FChar::IsDigit(C) || C == '0')
		{
			return false;
		}
	}

	// 중복 숫자 확인
	TSet<TCHAR> UniqueDigits;
	for (TCHAR C : InInput)
	{
		if (UniqueDigits.Contains(C))
		{
			return false;
		}
		UniqueDigits.Add(C);
	}

	return true;
}
