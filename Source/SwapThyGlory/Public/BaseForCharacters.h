#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "CharacterEnum.h"
#include "BaseForCharacters.generated.h"

class UPaperFlipbookComponent;
class UPaperFlipbook;
class UNiagaraComponent;

UCLASS()
class SWAPTHYGLORY_API ABaseForCharacters : public ACharacter
{
	GENERATED_BODY()

public:
	ABaseForCharacters();
	virtual void Tick(float DeltaTime) override;

	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	virtual void UnPossessed() override;
	void UpdateAnimationFlipbook(UPaperFlipbook* NewFlipbook);

	UPROPERTY(EditAnywhere, Category = "Animations")
	UPaperFlipbookComponent* FlipBook;
	
	UPROPERTY(EditDefaultsOnly, Category = "Animations")
	UPaperFlipbook* IdleFlipBook;
	
	UPROPERTY(EditDefaultsOnly, Category = "Animations")
	UPaperFlipbook* RunFlipBook;

	//Curently not used, after system for interaction was changed
	//UPROPERTY(VisibleInstanceOnly, Category = "Interactions")
	//bool isInteracting = false;

	UPROPERTY(EditAnywhere)
	ECharacterChoose Character;

	FORCEINLINE ECharacterChoose GetCharacter() const { return Character; }

	//Niagara
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Niagara")
	TObjectPtr<class UNiagaraSystem> SwapCharacterParticles;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Niagara")
	class UNiagaraComponent* SwapCharacterNiagaraSystem;

	void SpawnParticles();
protected:
	virtual void BeginPlay() override;
private:	

};
