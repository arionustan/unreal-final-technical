// The final platform. Gray while inactive. When all slots are filled it becomes active (green).
// When the player steps on the active platform it rises and shows YOU WIN with Restart.
#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "WinPlatform.generated.h"

class UStaticMeshComponent;
class UBoxComponent;

UCLASS(Blueprintable)
class FINALTECH_API AWinPlatform : public AActor
{
	GENERATED_BODY()
public:
	AWinPlatform();
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Platform") int32 SlotsRequired = 4;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Platform") float RiseHeight = 600.f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Platform") float RiseSpeed = 200.f;
	UPROPERTY(BlueprintReadOnly, Category = "Platform") int32 SlotsFilled = 0;
	UPROPERTY(BlueprintReadOnly, Category = "Platform") bool bActive = false;

	/** Called by a slot when a cube is placed into it. */
	UFUNCTION(BlueprintCallable, Category = "Platform") void SlotFilled();

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;
	UFUNCTION() void OnStep(UPrimitiveComponent* Comp, AActor* Other, UPrimitiveComponent* OtherComp, int32 BodyIndex, bool bFromSweep, const FHitResult& Hit);

	UPROPERTY(VisibleAnywhere) TObjectPtr<USceneComponent> Root;
	UPROPERTY(VisibleAnywhere) TObjectPtr<UStaticMeshComponent> Mesh;
	UPROPERTY(VisibleAnywhere) TObjectPtr<UBoxComponent> Trigger;

private:
	bool bRising = false;
	bool bWon = false;
	float Risen = 0.f;
};
