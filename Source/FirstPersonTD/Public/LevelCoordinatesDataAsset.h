#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "LevelCoordinatesDataAsset.generated.h"


USTRUCT(BlueprintType)
struct FLevelCoordinateArray
{
    GENERATED_BODY()
    

    UPROPERTY(EditAnywhere, BlueprintReadOnly)
    TArray<FVector> Coordinates;

    FLevelCoordinateArray() {}
    FLevelCoordinateArray(TArray<FVector> coords) : Coordinates(coords) {}
};

UCLASS(ClassGroup = (Custom))
class FIRSTPERSONTD_API ULevelCoordinatesDataAsset : public UDataAsset
{
    GENERATED_BODY()
    ULevelCoordinatesDataAsset();

public:
    UPROPERTY(EditAnywhere, BlueprintReadOnly)
    TMap<FName, FLevelCoordinateArray> LevelCoordinates;


};
