#include "CubeContainer.h"
#include "TechCube.h"
#include "TechUtil.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/World.h"

namespace
{
	// Container inner size 200x200, floor 300 above the ground.
	constexpr float FloorZ = 300.f;
}

ACubeContainer::ACubeContainer()
{
	CubeClass = ATechCube::StaticClass();
	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	RootComponent = Root;

	auto MakePart = [this](const TCHAR* Name, const FVector& Loc, const FVector& Scale)
	{
		UStaticMeshComponent* C = CreateDefaultSubobject<UStaticMeshComponent>(Name);
		C->SetupAttachment(Root);
		C->SetStaticMesh(TechUtil::CubeMesh());
		C->SetRelativeLocation(Loc);
		C->SetRelativeScale3D(Scale);
		return C;
	};
	// The cube mesh is 100x100x100, so scale 2.2 = 220 units.
	Floor = MakePart(TEXT("Floor"), FVector(0, 0, FloorZ), FVector(2.2f, 2.2f, 0.1f));
	WallN = MakePart(TEXT("WallN"), FVector(115, 0, FloorZ + 100), FVector(0.1f, 2.4f, 2.f));
	WallS = MakePart(TEXT("WallS"), FVector(-115, 0, FloorZ + 100), FVector(0.1f, 2.4f, 2.f));
	WallE = MakePart(TEXT("WallE"), FVector(0, 115, FloorZ + 100), FVector(2.2f, 0.1f, 2.f));
	WallW = MakePart(TEXT("WallW"), FVector(0, -115, FloorZ + 100), FVector(2.2f, 0.1f, 2.f));
	int32 i = 0;
	for (const FVector2D P : { FVector2D(110, 110), FVector2D(110, -110), FVector2D(-110, 110), FVector2D(-110, -110) })
	{
		Legs.Add(MakePart(*FString::Printf(TEXT("Leg%d"), i++), FVector(P.X, P.Y, FloorZ / 2.f), FVector(0.15f, 0.15f, FloorZ / 100.f)));
	}
}

void ACubeContainer::BeginPlay()
{
	Super::BeginPlay();
	const FLinearColor Glass(0.25f, 0.55f, 0.9f);
	for (UStaticMeshComponent* C : { Floor.Get(), WallN.Get(), WallS.Get(), WallE.Get(), WallW.Get() }) TechUtil::Paint(C, Glass, this);
	for (UStaticMeshComponent* L : Legs) TechUtil::Paint(L, FLinearColor(0.15f, 0.15f, 0.18f), this);

	// Spawn the 4 cubes inside the box, each its own color.
	const FLinearColor Colors[] = { FLinearColor(1, 0.15f, 0.1f), FLinearColor(0.1f, 0.9f, 0.2f), FLinearColor(0.15f, 0.35f, 1), FLinearColor(1, 0.85f, 0.1f) };
	const FVector Offsets[] = { FVector(45, 45, 0), FVector(45, -45, 0), FVector(-45, 45, 0), FVector(-45, -45, 0) };
	for (int32 i = 0; i < CubeCount && CubeClass; ++i)
	{
		const FVector Loc = GetActorTransform().TransformPosition(FVector(0, 0, FloorZ + 40) + Offsets[i % 4]);
		FActorSpawnParameters P;
		P.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
		ATechCube* Cube = GetWorld()->SpawnActorDeferred<ATechCube>(CubeClass, FTransform(GetActorRotation(), Loc));
		if (Cube)
		{
			Cube->Color = Colors[i % 4];
			Cube->FinishSpawning(FTransform(GetActorRotation(), Loc));
		}
	}
}

void ACubeContainer::Open()
{
	if (bOpen) return;
	bOpen = true;
	// The floor disappears and stops blocking, so the physics cubes fall down.
	Floor->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Floor->SetVisibility(false);
}
