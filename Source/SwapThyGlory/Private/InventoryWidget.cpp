#include "InventoryWidget.h"
#include "Components/Image.h"

void UInventoryWidget::SetImageBrush(UTexture2D* NewBrush)
{
	CurrentlyHoldedItemImage->SetBrushFromTexture(NewBrush);
}
