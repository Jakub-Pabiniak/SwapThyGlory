#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "BasicEventFlag.generated.h"

class UInteractActions;
class ABaseForCharacters;

UCLASS()
class SWAPTHYGLORY_API UBasicEventFlag : public UPrimaryDataAsset
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool EventHasHappened;

	// Instanced so that we can create list of actions in editor
	UPROPERTY(EditAnywhere, Instanced, Category = "Actions")
	TArray<UInteractActions*> Actions;

	virtual void CompleteFlag(AActor* Target, ABaseForCharacters* Interactor);
};
