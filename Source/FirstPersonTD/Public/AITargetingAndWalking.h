// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "LevelCoordinatesDataAsset.h"
#include "AITargetingAndWalking.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class FIRSTPERSONTD_API UAITargetingAndWalking : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UAITargetingAndWalking();

	UPROPERTY(EditAnywhere)
	AActor* Target;

	UPROPERTY(EditAnywhere)
	float Speed = 200.0f;
	UPROPERTY(EditAnywhere)
	bool Reached = false;
protected:
	// Called when the game starts
	virtual void BeginPlay() override;
	TArray<FVector> GetLocations();

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	ULevelCoordinatesDataAsset* LevelData;


	UPROPERTY(EditAnywhere)
	int step = 0;
	UPROPERTY(EditAnywhere)
	TArray<FVector> Coordinates;

		
};
