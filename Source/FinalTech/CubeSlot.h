// Reusable slot (BP_Slot is a Blueprint child of this class).
// Player stands near it and presses E: one cube from the inventory goes into the slot.
// Each slot holds only one cube. When it gets filled it tells the platform.
#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "CubeSlot.generated.h"

class UStaticMeshComponent;
class UBoxComponent;
class UTextRenderComponent;
class AWinPlatform;

UCLASS(Blueprintable)
class FINALTECH_API ACubeSlot : public AActor
{
	GENERATED_BODY()
public:
	ACubeSlot();
	/** The platform that counts filled slots (set in the level, Details panel). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Slot") TObjectPtr<AWinPlatform> Platform;
	UPROPERTY(BlueprintReadOnly, Category = "Slot") bool bFilled = false;

	UFUNCTION(BlueprintCallable, Category = "Slot") void TryPlaceCube();

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;
	UFUNCTION() void OnEnter(UPrimitiveComponent* Comp, AActor* Other, UPrimitiveComponent* OtherComp, int32 BodyIndex, bool bFromSweep, const FHitResult& Hit);
	UFUNCTION() void OnLeave(UPrimitiveComponent* Comp, AActor* Other, UPrimitiveComponent* OtherComp, int32 BodyIndex);

	UPROPERTY(VisibleAnywhere) TObjectPtr<USceneComponent> Root;
	UPROPERTY(VisibleAnywhere) TObjectPtr<UStaticMeshComponent> Pedestal;
	UPROPERTY(VisibleAnywhere) TObjectPtr<UStaticMeshComponent> PlacedCube;
	UPROPERTY(VisibleAnywhere) TObjectPtr<UBoxComponent> Zone;
	UPROPERTY(VisibleAnywhere) TObjectPtr<UTextRenderComponent> Hint;

private:
	bool bPlayerNear = false;
};
