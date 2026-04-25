#pragma once

#include "CoreMinimal.h"
#include "CharacterEnum.h"
#include "Engine/DataTable.h"
#include "DialogueStruct.generated.h"


//Struct of FDialogueStruct
USTRUCT(BlueprintType)
struct FDialogueStruct : public FTableRowBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dialogue")
	FText SpeakerName;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dialogue")
	FText DialogueText;	

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dialogue")
	ECharacterChoose SpeakerCharacter;
	
};