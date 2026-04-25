#pragma once

#include "CoreMinimal.h"
#include "ActionList.generated.h"

class UInteractActions;

//Struct of FActionList
USTRUCT(BlueprintType)
struct FActionList
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, Instanced, Category = "Actions")
	TArray<UInteractActions*> Actions;
};