#pragma once

#include "CoreMinimal.h"
#include "Camera/CameraActor.h"
#include "GamesMainCameraActor.generated.h"

/**
 * 
 */
UCLASS()
class SWAPTHYGLORY_API AGamesMainCameraActor : public ACameraActor
{
	GENERATED_BODY()
	
public:
	AGamesMainCameraActor();
	virtual void Tick(float DeltaTime) override;
protected:
	virtual void BeginPlay() override;

	void InterpolateCameraToTarget(AActor* TargetActor, float DeltaTime);
private:
};
