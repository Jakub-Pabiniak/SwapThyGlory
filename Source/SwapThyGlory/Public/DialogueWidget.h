#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "DialogueWidget.generated.h"

class UCanvasPanel;
class UImage;
class UVerticalBox;
class UTextBlock;

UCLASS()
class SWAPTHYGLORY_API UDialogueWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:

    UPROPERTY(meta = (BindWidget))
    UCanvasPanel* CanvasPanel;

    UPROPERTY(meta = (BindWidget))
    UImage* DialogueScreen;

    UPROPERTY(meta = (BindWidget))
    UVerticalBox* VerticalBox;

    UPROPERTY(meta = (BindWidget))
    UTextBlock* NameTextBlock;

    UPROPERTY(meta = (BindWidget))
    UTextBlock* TextBlock;

	void SetDialogueText(const FText& NewText);
	void SetNameText(const FText& NewText);
	void SetImageBrush(UTexture2D* NewBrush);
protected:

private:

};
