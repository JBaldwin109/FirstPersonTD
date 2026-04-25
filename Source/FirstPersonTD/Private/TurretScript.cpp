// Fill out your copyright notice in the Description page of Project Settings.


#include "TurretScript.h"
#include "Kismet/KismetMathLibrary.h"
#include "EnemyAi.h"
#include "Kismet/GameplayStatics.h"

// Sets default values for this component's properties
UTurretScript::UTurretScript()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UTurretScript::BeginPlay()
{
	Super::BeginPlay();

	// ...

}

void UTurretScript::Shoot() {
}

// Called every frame
void UTurretScript::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
	TArray<AActor*> ActorsWithTag;
	UGameplayStatics::GetAllActorsWithTag(GetWorld(), FName("Enemy"), ActorsWithTag);

	if (ActorsWithTag.Num() < 0)
	{
		return;
	}

	AEnemyAi* First = nullptr;

	for (int i = 0; i < ActorsWithTag.Num(); i++)
	{
		AEnemyAi* PotTarget = Cast<AEnemyAi>(ActorsWithTag[i]);
		if (First == nullptr)
		{
			if (FVector::Dist(PotTarget->GetActorLocation(), GetOwner()->GetActorLocation()) < 350.0) 
			{
				First = PotTarget;
				continue;
			}
		}
		
		bool accepted = FVector::Dist(PotTarget->GetActorLocation(), GetOwner()->GetActorLocation()) < 350.0
			&& PotTarget->Walking->step < First->Walking->step
			&& FVector::Dist(PotTarget->GetActorLocation(), PotTarget->Walking->Target->GetActorLocation()) < FVector::Dist(First->GetActorLocation(), First->Walking->Target->GetActorLocation());
		
		if (accepted)
		{
			First = PotTarget;
		}
	}
	if (First == nullptr)
	{
		return;
	}
	Target = First;

	FVector targetLocation = Target->GetActorLocation();
	FVector MyLocation = GetOwner()->GetActorLocation();

	if (FVector::Dist(targetLocation, MyLocation) > 10.0) 
	{
		FRotator LookAtRotation = UKismetMathLibrary::FindLookAtRotation(MyLocation, targetLocation);

		LookAtRotation.Yaw -= 90.0;
		LookAtRotation.Pitch = 0.0;

		GetOwner()->SetActorRotation(LookAtRotation);
	}
}

