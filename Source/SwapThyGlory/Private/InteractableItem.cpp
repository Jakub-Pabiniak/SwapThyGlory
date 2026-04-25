#include "InteractableItem.h"
#include "InteractionMenager.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/SphereComponent.h"
#include "Components/BillboardComponent.h"


// Sets default values
AInteractableItem::AInteractableItem()
{
	PrimaryActorTick.bCanEverTick = true;

	ItemMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ItemMesh"));
	RootComponent = ItemMesh;

	// Default expose it to interaction channel
	ItemMesh->SetCollisionResponseToChannel(ECollisionChannel::ECC_GameTraceChannel1, ECollisionResponse::ECR_Block);
	InteractionMenager = CreateDefaultSubobject<UInteractionMenager>(TEXT("InteractionMenager"));
	InteractionMenager->SetupAttachment(RootComponent);
	InteractionMenager->Button->SetupAttachment(InteractionMenager);
	InteractionMenager->CollisionSphere->SetupAttachment(InteractionMenager);
}

void AInteractableItem::BeginPlay()
{
	Super::BeginPlay();
}


void AInteractableItem::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}


