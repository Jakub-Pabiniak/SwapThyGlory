#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "InteractInterface.h"
#include "GameplayTagContainer.h"
#include "ActionList.h"
#include "InteractionMenager.generated.h"

class UMainGameGameInstance;
class UInteractActions;
class ABaseForCharacters;
class UBillboardComponent;
class USphereComponent;
class UTexture2D;
UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class SWAPTHYGLORY_API UInteractionMenager : public USceneComponent, public IInteractInterface
{
	GENERATED_BODY()

public:	
	UInteractionMenager();


	//Action list that will be executed if there is no rule for the currently holded item, should also be used for actions that are not related to any item
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Actions")
	FActionList DefaultActionList;

	//Map that determine which actionlist should be executed based on the tag of the currently holded item
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Actions")
	TMap<FGameplayTag, FActionList> InteractionRules;

	virtual void OnInteract(ABaseForCharacters* InteractingActor) override;

	UMainGameGameInstance* GameInstance;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UBillboardComponent* Button;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	USphereComponent* CollisionSphere;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Billboard")
	UTexture2D* BillboardSprite;

protected:
	virtual void BeginPlay() override;
	UFUNCTION()
	void OnSphereBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
	UFUNCTION()
	void OnSphereEndOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);
public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
};
