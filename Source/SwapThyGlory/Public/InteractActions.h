#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"

#include "Sound/SoundBase.h"         // For PlaySound action
#include "Kismet/GameplayStatics.h"  // For PlaySound action

#include "GameplayTagContainer.h"	 // For pickup action 	 
#include "MainGameGameInstance.h"	 // For pickup action
#include "InventoryWidget.h"		 // For pickup action
#include "Components/Image.h"

#include "InteractInterface.h"		 // For UseItem action

#include "BasicEventFlag.h"			 // For Completeing FlagAction	

#include "ActionList.h"				 // For Add New Actions Action
#include "InteractionMenager.h"
#include "BaseForCharacters.h"

#include "MyPlayerController.h"		 // For Start Dialogue Action
#include "DialogueMenager.h"		 // For Start Dialogue Action
#include "Engine/DataTable.h"		 // For Start Dialogue Action
#include "DialogueStruct.h"			 // For Start Dialogue Action

#include "InteractActions.generated.h"





class ABaseForCharacters;	 // For pickup action 
class UMaterialInterface;	 // For Changeing Material Action



//Base class for actions that will be executed on interact
UCLASS(Abstract, Blueprintable, EditInlineNew, DefaultToInstanced, CollapseCategories)
class SWAPTHYGLORY_API UInteractActions : public UObject
{
	GENERATED_BODY()
	
public:
	//This is function that will be overridden in every child class
	UFUNCTION(Category = "Action")
	virtual void ExecuteAction(AActor* Target, ABaseForCharacters* Interactor) {};
};

//Destroy Action
UCLASS(DisplayName = "Action: Destroy")
class SWAPTHYGLORY_API UAction_Destroy : public UInteractActions
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category ="Actor")
	AActor* ActorToDestroy;

	virtual void ExecuteAction(AActor* Target, ABaseForCharacters* Interactor) override
	{
		Target->Destroy();
	}
};

//Play Sound Action	
UCLASS(DisplayName = "Action: Play Sound")
class SWAPTHYGLORY_API UAction_PlaySound : public UInteractActions
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sound")
	USoundBase* SoundToPlay;

	virtual void ExecuteAction(AActor* Target, ABaseForCharacters* Interactor) override
	{
		if (SoundToPlay)
		{
			UGameplayStatics::PlaySoundAtLocation(Target, SoundToPlay, Target->GetActorLocation());
		}
	}
};

//Pickup Action
UCLASS(DisplayName = "Action: Pickup")
class SWAPTHYGLORY_API UAction_Pickup : public UInteractActions
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item")
	FGameplayTag ItemTag;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Image")
	UTexture2D* ItemImage;

	virtual void ExecuteAction(AActor* Target, ABaseForCharacters* Interactor) override
	{
		UMainGameGameInstance* GameInstance = CastChecked<UMainGameGameInstance>(GetWorld()->GetGameInstance());
		GameInstance->SetCurrentlyHoldedItem(ItemTag);
		AMyPlayerController* PlayerController = Cast<AMyPlayerController>(Interactor->GetController());
		PlayerController->InventoryWidgetInstance->CurrentlyHoldedItemImage->SetBrushFromTexture(ItemImage);
		PlayerController->InventoryWidgetInstance->SetVisibility(ESlateVisibility::Visible);
	}
};

// Use Item Action
// Action calls Event in Blueprints
// Action created to help faster implement small and simple logic, like turning on lights
UCLASS(DisplayName = "Action: Use Item")
class SWAPTHYGLORY_API UAction_UseItem : public UInteractActions
{
	GENERATED_BODY()
public:
	virtual void ExecuteAction(AActor* Target, ABaseForCharacters* Interactor) override
	{
		if (Target->GetClass()->ImplementsInterface(UInteractInterface::StaticClass()))
		{
			IInteractInterface::Execute_UseItem(Target, Target, Interactor);
		}
	}
};

// Change material Action
UCLASS(DisplayName = "Action: Change Material")
class SWAPTHYGLORY_API UAction_ChangeMaterial : public UInteractActions
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Material")
	UMaterialInterface* MaterialToApply;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mesh")
	UStaticMeshComponent* MeshToChange;

	virtual void ExecuteAction(AActor* Target, ABaseForCharacters* Interactor) override
	{
		if (MeshToChange && MaterialToApply)
		{
			MeshToChange->SetMaterial(0, MaterialToApply);
		}
	}
};

//Change Objects Color Action
UCLASS(DisplayName = "Action: Change Object's Color")
class SWAPTHYGLORY_API UAction_ChangeColor : public UInteractActions
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Color")
	FName ColorToApply;

	virtual void ExecuteAction(AActor* Target, ABaseForCharacters* Interactor) override
	{
		Target->Tags.Empty();
		Target->Tags.Add(ColorToApply);
		//if interactor doesn't have tag with color that we want to apply, we hide object and disable collision, otherwise we show it and enable collision
		if (!Interactor->Tags.Contains(ColorToApply))
		{
			Target->SetActorHiddenInGame(true);
			Target->SetActorEnableCollision(false);
		}
		else 
		{
			Target->SetActorHiddenInGame(false);
			Target->SetActorEnableCollision(true);
		}
	}
};

// Remove item from inventory Action
UCLASS(DisplayName = "Action: Remove Item From Inventory")
class SWAPTHYGLORY_API UAction_RemoveItemFromInventory : public UInteractActions
{
	GENERATED_BODY()
public:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Item")
	FGameplayTag ItemTag = FGameplayTag(); //setups gameplaytag to none

	virtual void ExecuteAction(AActor* Target, ABaseForCharacters* Interactor) override
	{
		UMainGameGameInstance* GameInstance = CastChecked<UMainGameGameInstance>(GetWorld()->GetGameInstance());
		GameInstance->SetCurrentlyHoldedItem(ItemTag);
		AMyPlayerController* PlayerController = Cast<AMyPlayerController>(Interactor->GetController());
		PlayerController->InventoryWidgetInstance->SetVisibility(ESlateVisibility::Collapsed);
	}
};

// Start Dialogue Action
UCLASS(DisplayName = "Action: Start Dialogue")
class SWAPTHYGLORY_API UAction_StartDialogue : public UInteractActions
{
	GENERATED_BODY()
public:

	

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dialogue")
	TMap <ECharacterChoose, UDataTable*> DialogueMap;

	virtual void ExecuteAction(AActor* Target, ABaseForCharacters* Interactor) override
	{
		ADialogueMenager* LevelsDialogueManager = Cast<AMyPlayerController>((GetWorld()->GetFirstPlayerController()))->DialogueMenager;
		UDataTable** DialogueDataTable = DialogueMap.Find(Interactor->Character);
		if (DialogueDataTable) 
		{
			LevelsDialogueManager->StartDialogue(*DialogueDataTable);
		}
	}
};

// Complete Flag Action
UCLASS(DisplayName = "Action: Complete Flag")
class SWAPTHYGLORY_API UAction_CompleteFlag : public UInteractActions
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Flag")
	UBasicEventFlag* EventToComplete;
	virtual void ExecuteAction(AActor* Target, ABaseForCharacters* Interactor) override
	{
		// Need to pass Target and Interactor as parameters, because Event may activate it's own actions
		EventToComplete->CompleteFlag(Target, Interactor);
	}
};

UCLASS(DisplayName = "Action: UnComplete Flag")
class SWAPTHYGLORY_API UAction_UnCompleteFlag : public UInteractActions
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Flag")
	UBasicEventFlag* EventToUnComplete;
	virtual void ExecuteAction(AActor* Target, ABaseForCharacters* Interactor) override
	{
		UMainGameGameInstance* GameInstance = CastChecked<UMainGameGameInstance>(Target->GetGameInstance());
		if (GameInstance->CompletedEvents.Find(EventToUnComplete->FlagID))
		{
			GameInstance->CompletedEvents.Remove(EventToUnComplete->FlagID);
		}
	}
};

// Add New Actions Action
// Add New Actions To Actor's Interaction Menager

UCLASS(DisplayName = "Action: Add New Actions")
class SWAPTHYGLORY_API UAction_AddNewActions : public UInteractActions
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Actor")
	AActor* TargetActor;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Actions")
	TMap<FGameplayTag, FActionList> NewRules;
	virtual void ExecuteAction(AActor* Target, ABaseForCharacters* Interactor) override
	{
		TargetActor->FindComponentByClass<UInteractionMenager>()->InteractionRules.Append(NewRules);
	}

};

//Clear Actions Action
UCLASS(DisplayName = "Action: Clear Actions")
class SWAPTHYGLORY_API UAction_ClearActions : public UInteractActions
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Actor")
	AActor* TargetActor;
	virtual void ExecuteAction(AActor* Target, ABaseForCharacters* Interactor) override
	{
		TargetActor->FindComponentByClass<UInteractionMenager>()->InteractionRules.Reset();
	}
};

//Action that checks if Flag is completed, if true, it executes one list of actions, if false, it executes another list of actions
UCLASS(DisplayName = "Action: If Flag Is Completed")
class SWAPTHYGLORY_API UAction_IfFlagIsCompleted : public UInteractActions
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Flag")
	UBasicEventFlag* FlagToCheck;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Actions")
	FActionList ActionsIfCompleted;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Actions")
	FActionList ActionsIfNotCompleted;
	virtual void ExecuteAction(AActor* Target, ABaseForCharacters* Interactor) override
	{
		UMainGameGameInstance* GameInstance = CastChecked<UMainGameGameInstance>(Target->GetGameInstance());
		if (GameInstance->CompletedEvents.Find(FlagToCheck->FlagID))
		{
			for (UInteractActions* Action : ActionsIfCompleted.Actions)
			{
				Action->ExecuteAction(Target, Interactor);
			}
		}
		else
		{
			for (UInteractActions* Action : ActionsIfNotCompleted.Actions)
			{
				Action->ExecuteAction(Target, Interactor);
			}
		}
	}
};