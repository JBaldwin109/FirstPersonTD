// Fill out your copyright notice in the Description page of Project Settings.


#include "AITargetingAndWalking.h"
#include "Kismet/KismetMathLibrary.h"
#include "Kismet/GameplayStatics.h"
#include "EnemyAi.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/CapsuleComponent.h"

// Sets default values for this component's properties
UAITargetingAndWalking::UAITargetingAndWalking()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...

	
}

TArray<FVector> UAITargetingAndWalking::GetLocations() {
	return LevelData->LevelCoordinates["TestMap"].Coordinates;
}


// Called when the game starts
void UAITargetingAndWalking::BeginPlay()
{
	Super::BeginPlay();

	// ...
	ULevelCoordinatesDataAsset* Coords = Cast<ULevelCoordinatesDataAsset>(
		StaticLoadObject(ULevelCoordinatesDataAsset::StaticClass(), nullptr, TEXT("/Game/Weapons/PathNodes.PathNodes"))
	);

	if (!Coords) 
	{
		UE_LOG(LogTemp, Warning, TEXT("Could not find Data Asset"));
		return;
	}
	else {
		LevelData = Coords;
	}

	if (LevelData != nullptr) 
	{
		Coordinates = GetLocations();
	}


	USkeletalMesh* Mesh = Cast<USkeletalMesh>(
		StaticLoadObject(USkeletalMesh::StaticClass(), nullptr, TEXT("/Game/Characters/Mannequins/Meshes/SKM_Manny_Simple.SKM_Manny_Simple"))
		);
	if (!Mesh) 
	{
		UE_LOG(LogTemp, Warning, TEXT("Could not load character mesh"));
		return;
	}

	USkeletalMeshComponent* SkeletalMeshComp = Cast<USkeletalMeshComponent>(
		GetOwner()->GetComponentByClass(USkeletalMeshComponent::StaticClass())
	);

	if (SkeletalMeshComp) 
	{
		SkeletalMeshComp->SetSkeletalMesh(Mesh);
		UE_LOG(LogTemp, Log, TEXT("Skeletal mesh set successfully!"));
	}
	else 
	{
		UE_LOG(LogTemp, Warning, TEXT("No SkeletalMeshComponent found on the actor"));
	}


	TArray<AActor*> ActorsWithTag;
	UGameplayStatics::GetAllActorsWithTag(GetWorld(), FName("Target"), ActorsWithTag);

	if (ActorsWithTag.Num() > 0)
	{
		Target = ActorsWithTag[0];
		UE_LOG(LogTemp, Log, TEXT("Target Found"));
	}
	else 
	{
		UE_LOG(LogTemp, Log, TEXT("Target Not Found"));
	}





}


// Called every frame
void UAITargetingAndWalking::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	if (!(Coordinates.Num() > 0)) 
	{
		return;
	}
	// ...
	FVector targetLocation;
	if (step >= Coordinates.Num()) 
	{
		targetLocation = Target->GetActorLocation();
		targetLocation.Z += 90;
	}
	else 
	{
		targetLocation = Coordinates[step];
	}
	FVector MyLocation = GetOwner()->GetActorLocation();

	if (FVector::Dist(targetLocation, MyLocation) > 10.0 && !Reached) 
	{
		FRotator LookAtRotation = UKismetMathLibrary::FindLookAtRotation(MyLocation, targetLocation);

		LookAtRotation.Yaw -= 90.0;
		LookAtRotation.Pitch = 0.0;

		GetOwner()->SetActorRotation(LookAtRotation);

		FVector Forward = GetOwner()->GetActorTransform().GetUnitAxis(EAxis::Y);


		FVector NewLocation = GetOwner()->GetActorLocation() + (Forward * Speed * DeltaTime);
		GetOwner()->SetActorLocation(NewLocation);
	}
	else if (step < Coordinates.Num()) 
	{
		step += 1;
		return;
	}
	else if (!Reached) 
	{
		Cast<AEnemyAi>(GetOwner())->GetMesh()->Stop();

		Cast<AEnemyAi>(GetOwner())->GetMesh()->SetCollisionProfileName(TEXT("Ragdoll"));
		Cast<AEnemyAi>(GetOwner())->GetMesh()->SetSimulatePhysics(true);
		Cast<AEnemyAi>(GetOwner())->GetMesh()->WakeAllRigidBodies();
		Cast<AEnemyAi>(GetOwner())->GetMesh()->bBlendPhysics = true;

		Reached = true;
	}
}
