// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "InteractInterface.generated.h"

class ABaseForCharacters;

// This class does not need to be modified.
UINTERFACE(MinimalAPI)
class UInteractInterface : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class SWAPTHYGLORY_API IInteractInterface
{
	GENERATED_BODY()

	// Add interface functions to this class. This is the class that will be inherited to implement this interface.
public:
	virtual void OnInteract(ABaseForCharacters* InteractingActor) = 0;

	UFUNCTION(BlueprintImplementableEvent, Category = "Action")
	void UseItem(AActor* Target, ABaseForCharacters* Interactor);
};
