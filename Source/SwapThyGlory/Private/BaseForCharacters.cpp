#include "BaseForCharacters.h"
#include "PaperFlipbookComponent.h"
#include "GameFramework/PawnMovementComponent.h" 
#include "Components/CapsuleComponent.h"

//Niagara
#include "NiagaraFunctionLibrary.h" 
#include "NiagaraSystem.h" 
#include "NiagaraComponent.h" 

ABaseForCharacters::ABaseForCharacters()
{
	PrimaryActorTick.bCanEverTick = true;

	//FlipBook
	FlipBook = CreateDefaultSubobject<UPaperFlipbookComponent>(TEXT("CharacterFlipbook"));
	FlipBook->SetLooping(true);
	FlipBook->SetFlipbook(IdleFlipBook);
	FlipBook->SetupAttachment(GetRootComponent());
	FlipBook->SetRelativeLocation(FVector(0.f, 0.f, 0.f));

	//Niagara
	SwapCharacterNiagaraSystem = CreateDefaultSubobject<UNiagaraComponent>(TEXT("SwapCharacterNiagaraSystem"));
	SwapCharacterNiagaraSystem->SetupAttachment(RootComponent);
}

void ABaseForCharacters::BeginPlay()
{
	Super::BeginPlay();

	
}

//General funtion for changing animation and flipbook, also changes character's rotation according to movement
void ABaseForCharacters::UpdateAnimationFlipbook(UPaperFlipbook* NewFlipbook)
{
	if (FlipBook->GetFlipbook() != NewFlipbook)
	{
		FlipBook->SetFlipbook(NewFlipbook);
	}

	//change character's rotation according to movement
	// don't change rotation if character is not moveing
	double CurrentVelocity = GetMovementComponent()->GetVelocityForNavMovement().X;
	if (CurrentVelocity < 0 && CurrentVelocity != 0)
		FlipBook->SetRelativeRotation(FRotator(0, 180, 0));
	else if (CurrentVelocity != 0)
		FlipBook->SetRelativeRotation(FRotator(0, 0, 0));
}

void ABaseForCharacters::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	GetMovementComponent()->Velocity.Size() > 0 ? UpdateAnimationFlipbook(RunFlipBook) : UpdateAnimationFlipbook(IdleFlipBook);

}

void ABaseForCharacters::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

void ABaseForCharacters::UnPossessed()
{
	Super::UnPossessed();

	//so animation does not longer gets played when player unpossess the character
	GetMovementComponent()->StopMovementImmediately();
}


//funtion called by MyPlayerController in SwitchCharacter function
void ABaseForCharacters::SpawnParticles()
{
	SwapCharacterNiagaraSystem = UNiagaraFunctionLibrary::SpawnSystemAttached(
		SwapCharacterParticles,
		GetRootComponent(), // Attach component
		NAME_None, // socket name
		FVector::ZeroVector, //location
		FRotator::ZeroRotator, //rotation
		GetActorScale(), //scale
		EAttachLocation::SnapToTarget, //attach location type
		true, //bAutoDestroy
		ENCPoolMethod::None, //PoolMethod
		true, //bAutoActivate
		true //bPreCullCheck
	);
}
