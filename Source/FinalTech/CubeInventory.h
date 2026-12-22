// Inventory of collected cubes + all UI (cube counter and YOU WIN screen).
// A World Subsystem lives exactly as long as the level, so after Restart the count is 0 again.
#pragma once
#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "CubeInventory.generated.h"

UCLASS()
class FINALTECH_API UCubeInventory : public UWorldSubsystem
{
	GENERATED_BODY()
public:
	static UCubeInventory* Get(const UObject* WorldContext);

	/** How many cubes the player carries right now. */
	UPROPERTY(BlueprintReadOnly, Category = "Inventory") int32 Count = 0;

	UFUNCTION(BlueprintCallable, Category = "Inventory") void AddCube();
	UFUNCTION(BlueprintCallable, Category = "Inventory") bool UseCube();
	UFUNCTION(BlueprintCallable, Category = "Inventory") void ShowWinScreen();

	virtual void OnWorldBeginPlay(UWorld& InWorld) override;
	virtual void Deinitialize() override;
	virtual bool ShouldCreateSubsystem(UObject* Outer) const override;

private:
	void ShowHud();
	void Remove(TSharedPtr<SWidget>& W);
	TSharedPtr<SWidget> Hud;
	TSharedPtr<SWidget> WinScreen;
	TWeakObjectPtr<class UGameViewportClient> Viewport;
};
