#include "MyPlayerController.h"
#include "EnhancedInputSubsystems.h"
#include "InputMappingContext.h"
#include "EnhancedInputComponent.h"
#include "InputActionValue.h"
#include "GameFramework/Character.h"
#include "BaseForCharacters.h"
#include "Kismet/KismetSystemLibrary.h"
#include "InteractInterface.h"
#include "InteractionMenager.h"
#include "Kismet/GameplayStatics.h"
#include "DialogueMenager.h"
#include "InventoryWidget.h"
void AMyPlayerController::BeginPlay()
{
	if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
	{
		Subsystem->AddMappingContext(DeafultMappingContext, 0);
	}

	//Shows actors with the same tag as starting character, unpleasant solution as it requires manually hidding all actors with color tags int the level, but it works and I don't have much time left to make it better
	for (const FName& Tag : GetPawn()->Tags)
	{
		ChangeColorVisibility(Tag, true);
	}

	DialogueMenager = Cast<ADialogueMenager>(UGameplayStatics::GetActorOfClass(GetWorld(), ADialogueMenager::StaticClass()));
	
	//Create and hide inventory widget
	InventoryWidgetInstance = CreateWidget<UInventoryWidget>(GetWorld(), InventoryWidgetClass);
	InventoryWidgetInstance->AddToViewport();
	InventoryWidgetInstance->SetVisibility(ESlateVisibility::Collapsed);
}

void AMyPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();
	UEnhancedInputComponent* EnhancedInput = CastChecked<UEnhancedInputComponent>(InputComponent);
	if (EnhancedInput)
	{
		EnhancedInput->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AMyPlayerController::Move);
		EnhancedInput->BindAction(SwitchCharacterAction, ETriggerEvent::Started, this, &AMyPlayerController::OnSwitchCharacterAction);
		EnhancedInput->BindAction(InteractAction, ETriggerEvent::Started, this, &AMyPlayerController::OnInteractionAction);
		EnhancedInput->BindAction(DialogueAction, ETriggerEvent::Started, this, &AMyPlayerController::OnDialogueAction);
	}
}

//Moveing
void AMyPlayerController::Move(const FInputActionValue& Value)
{
	APawn* ControlledPawn = GetPawn();
	if (ControlledPawn)
	{
		const FVector2D MovementVector = Value.Get<FVector2D>();
		ControlledPawn->AddMovementInput(ControlledPawn->GetActorForwardVector(), MovementVector.Y);
		ControlledPawn->AddMovementInput(ControlledPawn->GetActorRightVector(), -MovementVector.X);
	}
}

//Character Switch binded to input, finds nearest character 
void AMyPlayerController::OnSwitchCharacterAction(const FInputActionValue& Value)
{
	// array of object types to trace for
	TArray<TEnumAsByte<EObjectTypeQuery>> ObjectTypes;
	ObjectTypes.Add(UEngineTypes::ConvertToObjectType(ECollisionChannel::ECC_Pawn));

	// Prepare ignore list and add the current pawn if valid
	TArray<AActor*> IgnoreActors;
	ABaseForCharacters* CurrentPawn = CastChecked<ABaseForCharacters>(GetPawn());
	IgnoreActors.Add(CurrentPawn);


	EDrawDebugTrace::Type DrawDebugType = EDrawDebugTrace::None;

	//returns only nearest character
	FHitResult HitResult;
	UKismetSystemLibrary::SphereTraceSingleForObjects(
		this, // WorldContextObject 
		CurrentPawn->GetActorLocation(), // Start
		CurrentPawn->GetActorLocation(), // End
		500.f, // Radius
		ObjectTypes, // ObjectTypes
		false, // bTraceComplex
		IgnoreActors, // ActorsToIgnore
		DrawDebugType, // DrawDebugType
		HitResult, // OutHit
		true // bIgnoreSelf
	);

	//switch character if there is a character in range
	if (HitResult.GetActor())
	{
		ABaseForCharacters* HitCharacter = Cast<ABaseForCharacters>(HitResult.GetActor());
		if (HitCharacter)
		{
			SwitchCharacter(CurrentPawn, HitCharacter);
		}
	}
}


//Possesing and unpossesing + Spawn niagara particle
void AMyPlayerController::SwitchCharacter(ABaseForCharacters* CurrentCharacter, ABaseForCharacters* NewCharacter)
{
	if (NewCharacter)
	{
		//Hides actors with the same tag as the current character
		for (const FName& Tag : CurrentCharacter->Tags)
		{
			ChangeColorVisibility(Tag, false);
		}

		//Unpossess() //didn't find any difference between using Unpossess() and not using it
		Possess(NewCharacter);
		CurrentCharacter->SpawnParticles();
		NewCharacter->SpawnParticles();

		//Shows actors with the same tag as the new character
		for (const FName& Tag : NewCharacter->Tags)
		{
			ChangeColorVisibility(Tag, true);
		}
	}
}

void AMyPlayerController::OnInteractionAction(const FInputActionValue& Value)
{
	
	// Ignore list
	TArray<AActor*> IgnoreActors;

	ETraceTypeQuery TraceType = UEngineTypes::ConvertToTraceType(ECollisionChannel::ECC_GameTraceChannel1);

	//returns only nearest object that can be interacted with
	FHitResult HitResult;
	UKismetSystemLibrary::SphereTraceSingle(
		this, // WorldContextObject 
		GetPawn()->GetActorLocation(), // Start
		GetPawn()->GetActorLocation(), // End
		250.f, // Radius
		TraceType, // which channel
		false, // bTraceComplex
		IgnoreActors, // ActorsToIgnore
		EDrawDebugTrace::None,
		HitResult, // OutHit
		true // bIgnoreSelf
	);

	if (HitResult.GetActor())
	{
		UInteractionMenager* InteractionMenager = HitResult.GetActor()->FindComponentByClass<UInteractionMenager>();
		if (InteractionMenager)
		{ 
			InteractionMenager->OnInteract(Cast<ABaseForCharacters>(GetPawn()));
		}
	}
}

void AMyPlayerController::OnDialogueAction(const FInputActionValue& Value)
{
	DialogueMenager->NextDialogue();
}

// Performace wise it would be better to do it in manager that holds list of all objects of given color, but for the sake of simplicity and time I decided to do it like this, since there won't be that many actors on a level
void AMyPlayerController::ChangeColorVisibility(FName Tag, bool bVisibility)
{
	
	TArray<AActor*> OutActors;
	UGameplayStatics::GetAllActorsOfClassWithTag(
		this, // WorldContextObject
		AActor::StaticClass(), // SearchingForAllActorsOnTheLevel
		Tag, // TagFilter
		OutActors // OutActors
	);
	for (AActor* Actor : OutActors)
	{
		//exclude Characters from hidding
		if (!Actor->IsA<ACharacter>())
		{ 
			//GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Yellow, TEXT("Actor's Visibility Has Been Changed"));
			Actor->SetActorHiddenInGame(!bVisibility);
			Actor->SetActorEnableCollision(bVisibility);
		}
	}
}

