// Fill out your copyright notice in the Description page of Project Settings.


#include "EnemyAi.h"

AEnemyAi::AEnemyAi()
{
    PrimaryActorTick.bCanEverTick = true;

    // Create the behavior component
    Walking = CreateDefaultSubobject<UAITargetingAndWalking>(TEXT("WalkingComponent"));

    static ConstructorHelpers::FObjectFinder<UAnimSequence> Anim(TEXT("/Game/Characters/Mannequins/Anims/Unarmed/Walk/MF_Unarmed_Walk_Fwd.MF_Unarmed_Walk_Fwd"));
    if (Anim.Succeeded())
    {
        MyAnimation = Anim.Object;
    }
    Tags.Add(FName("Enemy"));
}

void AEnemyAi::BeginPlay()
{
    Super::BeginPlay();
    // Any initialization

    GetMesh()->SetRelativeLocation(FVector(0.0f, 0.0f, -90.0f));
    if (MyAnimation)
    {
        UE_LOG(LogTemp, Log, TEXT("Setting Animation"));
        GetMesh()->SetAnimationMode(EAnimationMode::AnimationSingleNode);
        GetMesh()->SetAnimation(MyAnimation);
        GetMesh()->Play(true);
    }
}

void AEnemyAi::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
    // Optional: tick behavior component logic
}

