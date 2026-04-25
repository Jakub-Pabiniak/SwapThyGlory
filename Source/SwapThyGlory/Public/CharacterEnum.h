#pragma once

UENUM(BlueprintType)
enum class ECharacterChoose : uint8
{
	ESC_King UMETA(DisplayName = "King"),
	ESC_Jester UMETA(DisplayName = "Jester"),
	ESC_Knight UMETA(DisplayName = "Knight"),
	ESC_Chef UMETA(DisplayName = "Chef"),
	ESC_Rat UMETA(DisplayName = "Rat"),
};
