// Fill out your copyright notice in the Description page of Project Settings.


#include "GamesMainCameraActor.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/PlayerController.h"

AGamesMainCameraActor::AGamesMainCameraActor()
{
	PrimaryActorTick.bCanEverTick = true;
}

void AGamesMainCameraActor::BeginPlay()
{
	Super::BeginPlay();

	APlayerController* PlayerController = GetWorld()->GetFirstPlayerController();
	if (PlayerController)
	{
		PlayerController->SetViewTargetWithBlend(this, 0.f);
	}
}


void AGamesMainCameraActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	InterpolateCameraToTarget(GetWorld()->GetFirstPlayerController()->GetPawn(), DeltaTime);
}

void AGamesMainCameraActor::InterpolateCameraToTarget(AActor* TargetActor, float DeltaTime)
{
	FVector NewLocation = FMath::VInterpTo(GetActorLocation(), FVector(TargetActor->GetActorLocation().X, GetActorLocation().Y, TargetActor->GetActorLocation().Z+300), DeltaTime, 1.f);
	SetActorLocation(NewLocation);
}


