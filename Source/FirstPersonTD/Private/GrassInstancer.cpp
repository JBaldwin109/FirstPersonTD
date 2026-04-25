// Fill out your copyright notice in the Description page of Project Settings.


#include "GrassInstancer.h"
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/InstancedStaticMeshComponent.h"
#include <string>
#include "Math/UnrealMathUtility.h"


// Sets default values for this component's properties
UGrassInstancer::UGrassInstancer()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
	Owner = GetOwner();
	

}


// Called when the game starts
void UGrassInstancer::BeginPlay()
{
	Super::BeginPlay();

	for (int i = 0; i < 8; i++) {
		TCHAR Letter = 'A' + i;

		FString Path = FString::Printf(
			TEXT("/Game/Import/Objects/Grass/vlkhcbxia_tier_0/StaticMeshes/SM_vlkhcbxia_Var%c.SM_vlkhcbxia_Var%c"),
			Letter,
			Letter
		);
		UStaticMesh* Mesh = Cast<UStaticMesh>(
			StaticLoadObject(UStaticMesh::StaticClass(), nullptr, *Path)
		);
		if (!Mesh) {
			UE_LOG(LogTemp, Warning, TEXT("Could not find Grass Asset with static mesh load"));
			UE_LOG(LogTemp, Warning, TEXT("%s"), *Path);
		}
		else {
			GrassInstances[i]->SetStaticMesh(Mesh);
		}
	}
	FTransform InstanceTransform;
	for (int i = 0; i < instances; i++) {
		float x = (FMath::FRand() - 0.5) * 20000;
		float y = (FMath::FRand() - 0.5) * 20000;
		int type = FMath::RandRange(0, 7);

		InstanceTransform.SetLocation(FVector(x, y, 0));
		InstanceTransform.SetScale3D(FVector(2, 2, 2));
		GrassInstances[type]->AddInstance(InstanceTransform);
	}
	
}


// Called every frame
void UGrassInstancer::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

