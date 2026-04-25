// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "GameplayTagContainer.h"
#include "MainGameGameInstance.generated.h"

UCLASS()
class SWAPTHYGLORY_API UMainGameGameInstance : public UGameInstance
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "")
	FGameplayTag CurrentlyHoldedItem;

	FORCEINLINE FGameplayTag GetCurrentlyHoldedItem() const { return CurrentlyHoldedItem; }
	FORCEINLINE void SetCurrentlyHoldedItem(const FGameplayTag& NewItemTag) { CurrentlyHoldedItem = NewItemTag; }

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "")
	UTexture2D* CurrentlyHoldedItemImage;

protected:

private:
};
