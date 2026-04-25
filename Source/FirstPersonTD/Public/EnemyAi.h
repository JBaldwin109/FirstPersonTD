// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"

#include "AITargetingAndWalking.h"
#include "EnemyAi.generated.h"

/**
 * 
 */
UCLASS()
class FIRSTPERSONTD_API AEnemyAi : public ACharacter
{
	GENERATED_BODY()
	

public:
    AEnemyAi();

protected:
    virtual void BeginPlay() override;

public:
    virtual void Tick(float DeltaTime) override;

    // Behavior component
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
    UAITargetingAndWalking* Walking;


    UPROPERTY()
    UAnimationAsset* MyAnimation;
};
