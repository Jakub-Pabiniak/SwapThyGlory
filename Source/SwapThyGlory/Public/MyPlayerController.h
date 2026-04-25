#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "InputActionValue.h"
#include "MyPlayerController.generated.h"

class UInputMappingContext;
class UInputAction;
class ABaseForCharacters;
class ADialogueMenager;
class UInventoryWidget;

UCLASS()
class SWAPTHYGLORY_API AMyPlayerController : public APlayerController
{
	GENERATED_BODY()
	
public:
	void SwitchCharacter(ABaseForCharacters* CurrentCharacter, ABaseForCharacters* NewCharacter);

	// Default mapping context for character movement and interactions
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	UInputMappingContext* DeafultMappingContext;

	// Separate mapping context for dialogue interactions
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	UInputMappingContext* DialogueMappingContext;

	//Level's Dialogue Menager
	UPROPERTY(VisibleInstanceOnly, Category="Dialogue")
	ADialogueMenager* DialogueMenager;

	UPROPERTY(EditDefaultsOnly, Category = "UI")
	TSubclassOf<UInventoryWidget> InventoryWidgetClass;

	UPROPERTY(VisibleAnywhere, Category = "UI")
	UInventoryWidget* InventoryWidgetInstance;

protected:
	virtual void BeginPlay() override;
	virtual void SetupInputComponent() override;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	UInputAction* MoveAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	UInputAction* SwitchCharacterAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	UInputAction* InteractAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	UInputAction* DialogueAction;

	void Move(const FInputActionValue& Value);
	void OnSwitchCharacterAction(const FInputActionValue& Value);
	void OnInteractionAction(const FInputActionValue& Value);
	void OnDialogueAction(const FInputActionValue& Value);
	// bVisiblity is used to determine if actors with the given tag should be made (true)visible or (false)hidden
	void ChangeColorVisibility(FName Tag, bool bVisibility);

private:
	
};
