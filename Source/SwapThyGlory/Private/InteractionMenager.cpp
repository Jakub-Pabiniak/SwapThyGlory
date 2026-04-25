#include "InteractionMenager.h"
#include "GameplayTagContainer.h"
#include "MainGameGameInstance.h"
#include "ActionList.h"
#include "InteractActions.h"	
#include "Components/SphereComponent.h"
#include "Components/BillboardComponent.h"
UInteractionMenager::UInteractionMenager()
{
	PrimaryComponentTick.bCanEverTick = true;

	Button = CreateDefaultSubobject<UBillboardComponent>(TEXT("Button"));
	CollisionSphere = CreateDefaultSubobject<USphereComponent>(TEXT("CollisionSphere"));
}


void UInteractionMenager::BeginPlay()
{
	Super::BeginPlay();

	GameInstance = CastChecked<UMainGameGameInstance>(GetWorld()->GetGameInstance());

	Button->SetHiddenInGame(false);
	Button->SetSprite(BillboardSprite);
	Button->SetVisibility(false);
	
	CollisionSphere->SetGenerateOverlapEvents(true);
	CollisionSphere->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	CollisionSphere->SetCollisionResponseToAllChannels(ECR_Ignore);
	CollisionSphere->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
	CollisionSphere->OnComponentBeginOverlap.AddDynamic(this, &UInteractionMenager::OnSphereBeginOverlap);
	CollisionSphere->OnComponentEndOverlap.AddDynamic(this, &UInteractionMenager::OnSphereEndOverlap);
}

void UInteractionMenager::OnSphereBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	Button->SetVisibility(true);
}

void UInteractionMenager::OnSphereEndOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	Button->SetVisibility(false);
}




// Called every frame
void UInteractionMenager::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

}

void UInteractionMenager::OnInteract(ABaseForCharacters* InteractingActor)
{
	FActionList* ActionListToExecute = InteractionRules.Find(GameInstance->GetCurrentlyHoldedItem());
	if (ActionListToExecute)
	{
		for (UInteractActions* Action : ActionListToExecute->Actions)
		{
			if (Action)
			{
				Action->ExecuteAction(GetOwner(), InteractingActor);
			}
		}
	}

	//If there is no rule for currently holded item, execute default action list
	else
	{
		for (UInteractActions* Action : DefaultActionList.Actions)
		{
			if (Action)
			{
				Action->ExecuteAction(GetOwner(), InteractingActor);
			}
		}
	}
}

