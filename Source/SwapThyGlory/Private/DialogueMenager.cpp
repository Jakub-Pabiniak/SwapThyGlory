#include "DialogueMenager.h"
#include "MyPlayerController.h"
#include "EnhancedInputSubsystems.h"
#include "InputMappingContext.h"
#include "DialogueWidget.h"
#include "DialogueStruct.h"
#include "Engine/DataTable.h"

ADialogueMenager::ADialogueMenager()
{
	PrimaryActorTick.bCanEverTick = true;

}

void ADialogueMenager::BeginPlay()
{
	Super::BeginPlay();
	
	//Create a widget, add it to viewport, and hide it by collapsing
	DialogueWidgetInstance = CreateWidget<UDialogueWidget>(GetWorld(), DialogueWidgetClass);
	DialogueWidgetInstance->AddToViewport();
	DialogueWidgetInstance->SetVisibility(ESlateVisibility::Collapsed);
}

void ADialogueMenager::StartDialogue(UDataTable* DialogueDataTable)
{
	//Change mapping context so Player can only use dialogue related inputs
	AMyPlayerController* Controller = Cast<AMyPlayerController>(GetWorld()->GetFirstPlayerController());
	if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(Controller->GetLocalPlayer()))
	{
		Subsystem->RemoveMappingContext(Controller->DeafultMappingContext);
		Subsystem->AddMappingContext(Controller->DialogueMappingContext, 0);
	}
	DialogueWidgetInstance->SetVisibility(ESlateVisibility::Visible);
	DialogueData = DialogueDataTable;
	NextDialogue();
}

void ADialogueMenager::NextDialogue()
{
	TArray<FName> RowNames = DialogueData->GetRowNames();

	if (RowNames.IsValidIndex(CurrentDialogueIndex))
	{
		FDialogueStruct* NextDialogue = DialogueData->FindRow<FDialogueStruct>(RowNames[CurrentDialogueIndex], TEXT(""));
		if (NextDialogue)
		{
			CurrentDialogueIndex++;
			DialogueWidgetInstance->SetNameText(NextDialogue->SpeakerName);
			DialogueWidgetInstance->SetDialogueText(NextDialogue->DialogueText);
			switch (NextDialogue->SpeakerCharacter)
			{
			case ECharacterChoose::ESC_King:
				DialogueWidgetInstance->SetImageBrush(KingWindowTexture); // Set image for King character
				break;
			case ECharacterChoose::ESC_Jester:
				DialogueWidgetInstance->SetImageBrush(JesterWindowTexture); // Set image for Jester character
				break;
			case ECharacterChoose::ESC_Knight:
				DialogueWidgetInstance->SetImageBrush(KnightWindowTexture); // Set image for Knight character
				break;
			case ECharacterChoose::ESC_Chef:
				DialogueWidgetInstance->SetImageBrush(ChefWindowTexture); // Set image for Chef character
				break;
			case ECharacterChoose::ESC_Rat:
				DialogueWidgetInstance->SetImageBrush(RatWindowTexture); // Set image for Rat character
				break;
			}
		}
	}

	//if there is no next dialogue, end the dialogue
	else
	{
		EndDialogue();
	}
}
	

void ADialogueMenager::EndDialogue()
{
	//Change mapping context back to default so Player can move and interact again
	AMyPlayerController* Controller = Cast<AMyPlayerController>(GetWorld()->GetFirstPlayerController());
	if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(Controller->GetLocalPlayer()))
	{
		Subsystem->RemoveMappingContext(Controller->DialogueMappingContext);
		Subsystem->AddMappingContext(Controller->DeafultMappingContext, 0);
	}

	//Hide widget
	DialogueWidgetInstance->SetVisibility(ESlateVisibility::Collapsed);
	CurrentDialogueIndex = 0;
}

void ADialogueMenager::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

