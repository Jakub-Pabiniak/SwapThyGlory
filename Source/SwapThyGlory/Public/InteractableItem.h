// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GameplayTagContainer.h"
#include "InteractableItem.generated.h"

class UStaticMeshComponent;
class UInteractionMenager;

UCLASS()
class SWAPTHYGLORY_API AInteractableItem : public AActor
{
	GENERATED_BODY()
	
public:	
	AInteractableItem();
	
	virtual void Tick(float DeltaTime) override;

	UPROPERTY(EditDefaultsOnly)
	UStaticMeshComponent* ItemMesh;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item Settings")
	FGameplayTag ItemIdentityTag;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Interaction")
	UInteractionMenager* InteractionMenager;

protected:
	virtual void BeginPlay() override;

private:	
	

};
