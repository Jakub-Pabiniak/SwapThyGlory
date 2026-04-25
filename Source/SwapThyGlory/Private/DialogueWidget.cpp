#include "DialogueWidget.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"

void UDialogueWidget::SetDialogueText(const FText& NewText)
{
	TextBlock->SetText(NewText);
}

void UDialogueWidget::SetNameText(const FText& NewText)
{
	NameTextBlock->SetText(NewText);
}

void UDialogueWidget::SetImageBrush(UTexture2D* NewBrush)
{
	DialogueScreen->SetBrushFromTexture(NewBrush);
}
