// Fill out your copyright notice in the Description page of Project Settings.


#include "SpawningEnemies.h"
#include "EnemyAi.h"

// Sets default values for this component's properties
USpawningEnemies::USpawningEnemies()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}

void USpawningEnemies::SpawnEnemy() {
	GetWorld()->SpawnActor<AEnemyAi>(AEnemyAi::StaticClass(), GetOwner()->GetActorTransform());
	UE_LOG(LogTemp, Log, TEXT("Spwaning at %f, %f, %f"), GetOwner()->GetActorLocation().X, GetOwner()->GetActorLocation().Y, GetOwner()->GetActorLocation().Z);
}


FTimerHandle TimerHandle;

// Called when the game starts
void USpawningEnemies::BeginPlay()
{
	Super::BeginPlay();

	// ...
	GetWorld()->GetTimerManager().SetTimer(
		TimerHandle,
		this,
		&USpawningEnemies::SpawnEnemy,
		2.0f,   // delay in seconds
		true   // loop?
	);
	
}


// Called every frame
void USpawningEnemies::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

