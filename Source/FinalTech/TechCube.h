// A collectible cube. Physics is on, so when the container opens it falls out.
// When the player touches it, it disappears and the inventory count goes up.
#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TechCube.generated.h"

class UStaticMeshComponent;
class USphereComponent;

UCLASS(Blueprintable)
class FINALTECH_API ATechCube : public AActor
{
	GENERATED_BODY()
public:
	ATechCube();
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Cube") FLinearColor Color = FLinearColor(1.f, 0.8f, 0.1f);

protected:
	virtual void BeginPlay() override;
	UFUNCTION() void OnPickup(UPrimitiveComponent* Comp, AActor* Other, UPrimitiveComponent* OtherComp, int32 BodyIndex, bool bFromSweep, const FHitResult& Hit);

	UPROPERTY(VisibleAnywhere) TObjectPtr<UStaticMeshComponent> Mesh;
	UPROPERTY(VisibleAnywhere) TObjectPtr<USphereComponent> PickupSphere;
};
