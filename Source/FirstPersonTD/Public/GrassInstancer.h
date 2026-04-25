// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/SceneComponent.h"
#include "GrassInstancer.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class FIRSTPERSONTD_API UGrassInstancer : public USceneComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UGrassInstancer();
	UPROPERTY(EditAnywhere)
	uint16 instances = 0;

	UPROPERTY(EditAnywhere)
	UInstancedStaticMeshComponent* GrassInstances[8];

	AActor* Owner;
	wchar_t path[256];
protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

		
};
