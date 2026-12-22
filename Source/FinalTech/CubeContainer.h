// A box with 4 cubes trapped inside, standing on legs. Open() removes the floor, the cubes fall out.
#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "CubeContainer.generated.h"

class UStaticMeshComponent;
class ATechCube;

UCLASS(Blueprintable)
class FINALTECH_API ACubeContainer : public AActor
{
	GENERATED_BODY()
public:
	ACubeContainer();
	UFUNCTION(BlueprintCallable, Category = "Container") void Open();
	UFUNCTION(BlueprintPure, Category = "Container") bool IsOpen() const { return bOpen; }

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Container") TSubclassOf<ATechCube> CubeClass;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Container") int32 CubeCount = 4;

protected:
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere) TObjectPtr<USceneComponent> Root;
	UPROPERTY(VisibleAnywhere) TObjectPtr<UStaticMeshComponent> Floor;
	UPROPERTY(VisibleAnywhere) TObjectPtr<UStaticMeshComponent> WallN;
	UPROPERTY(VisibleAnywhere) TObjectPtr<UStaticMeshComponent> WallS;
	UPROPERTY(VisibleAnywhere) TObjectPtr<UStaticMeshComponent> WallE;
	UPROPERTY(VisibleAnywhere) TObjectPtr<UStaticMeshComponent> WallW;
	UPROPERTY(VisibleAnywhere) TArray<TObjectPtr<UStaticMeshComponent>> Legs;

private:
	bool bOpen = false;
};
