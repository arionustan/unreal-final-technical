// A floor button. When the player steps on it, it presses down, turns green and opens the container.
#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "FloorButton.generated.h"

class UStaticMeshComponent;
class UBoxComponent;
class ACubeContainer;

UCLASS(Blueprintable)
class FINALTECH_API AFloorButton : public AActor
{
	GENERATED_BODY()
public:
	AFloorButton();
	/** Which container this button opens (set in the level, Details panel). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Button") TObjectPtr<ACubeContainer> Container;

protected:
	virtual void BeginPlay() override;
	UFUNCTION() void OnStep(UPrimitiveComponent* Comp, AActor* Other, UPrimitiveComponent* OtherComp, int32 BodyIndex, bool bFromSweep, const FHitResult& Hit);

	UPROPERTY(VisibleAnywhere) TObjectPtr<USceneComponent> Root;
	UPROPERTY(VisibleAnywhere) TObjectPtr<UStaticMeshComponent> Base;
	UPROPERTY(VisibleAnywhere) TObjectPtr<UStaticMeshComponent> Cap;
	UPROPERTY(VisibleAnywhere) TObjectPtr<UBoxComponent> Trigger;
private:
	bool bPressed = false;
};
