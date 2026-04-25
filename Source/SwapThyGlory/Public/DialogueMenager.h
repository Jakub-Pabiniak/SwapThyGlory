/*
* This should be a subsystem, but I have no time to do it, I had to stick to my first thought.
*/
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "DialogueMenager.generated.h"

class UDialogueWidget;
class UDataTable;
UCLASS()
class SWAPTHYGLORY_API ADialogueMenager : public AActor
{
	GENERATED_BODY()
	
public:	
	ADialogueMenager();
	virtual void Tick(float DeltaTime) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dialogue")
	UTexture2D* KingWindowTexture;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dialogue")
	UTexture2D* JesterWindowTexture;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dialogue")
	UTexture2D* KnightWindowTexture;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dialogue")
	UTexture2D* ChefWindowTexture;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dialogue")
	UTexture2D* RatWindowTexture;

	UPROPERTY(EditDefaultsOnly, Category = "Dialogue")
	TSubclassOf<UDialogueWidget> DialogueWidgetClass;

	UPROPERTY(VisibleInstanceOnly, Category = "Dialogue")
	UDataTable* DialogueData;

	UDialogueWidget* DialogueWidgetInstance;

	int32 CurrentDialogueIndex = 0;

	void StartDialogue(UDataTable* DialogueDataTable);
	void NextDialogue();
	void EndDialogue();
protected:
	virtual void BeginPlay() override;

	
private:	
	

};
