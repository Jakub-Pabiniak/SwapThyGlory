#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "InventoryWidget.generated.h"

class UCanvasPanel;
class UImage;

UCLASS()
class SWAPTHYGLORY_API UInventoryWidget : public UUserWidget
{
    GENERATED_BODY()

public:

    UPROPERTY(meta = (BindWidget))
    UCanvasPanel* CanvasPanel;

    UPROPERTY(meta = (BindWidget))
    UImage* CurrentlyHoldedItemImage;

    void SetImageBrush(UTexture2D* NewBrush);
protected:

private:

};