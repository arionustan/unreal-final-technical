#include "WinPlatform.h"
#include "CubeInventory.h"
#include "TechUtil.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/Character.h"

AWinPlatform::AWinPlatform()
{
	PrimaryActorTick.bCanEverTick = true;
	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	RootComponent = Root;
	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	Mesh->SetupAttachment(Root);
	Mesh->SetStaticMesh(TechUtil::CubeMesh());
	Mesh->SetRelativeScale3D(FVector(3.f, 3.f, 0.3f));
	Mesh->SetRelativeLocation(FVector(0, 0, 15));
	Trigger = CreateDefaultSubobject<UBoxComponent>(TEXT("Trigger"));
	Trigger->SetupAttachment(Root);
	Trigger->SetBoxExtent(FVector(140, 140, 60));
	Trigger->SetRelativeLocation(FVector(0, 0, 90));
	Trigger->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
}

void AWinPlatform::BeginPlay()
{
	Super::BeginPlay();
	TechUtil::Paint(Mesh, FLinearColor(0.35f, 0.35f, 0.38f), this); // inactive = gray
	Trigger->OnComponentBeginOverlap.AddDynamic(this, &AWinPlatform::OnStep);
}

void AWinPlatform::SlotFilled()
{
	SlotsFilled++;
	if (!bActive && SlotsFilled >= SlotsRequired)
	{
		bActive = true;
		TechUtil::Paint(Mesh, FLinearColor(0.1f, 1.f, 0.25f), this); // active = green
	}
}

void AWinPlatform::OnStep(UPrimitiveComponent*, AActor* Other, UPrimitiveComponent*, int32, bool, const FHitResult&)
{
	const ACharacter* Player = Cast<ACharacter>(Other);
	if (!Player || !Player->IsPlayerControlled()) return;
	if (bActive && !bRising) bRising = true;
}

void AWinPlatform::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (!bRising || bWon) return;
	// Move up every frame. The character standing on it rides along.
	const float Step = FMath::Min(RiseSpeed * DeltaSeconds, RiseHeight - Risen);
	Risen += Step;
	AddActorWorldOffset(FVector(0, 0, Step));
	if (Risen >= RiseHeight)
	{
		bWon = true;
		if (UCubeInventory* Inv = UCubeInventory::Get(this)) Inv->ShowWinScreen();
	}
}
