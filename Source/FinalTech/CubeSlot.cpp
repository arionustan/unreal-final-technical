#include "CubeSlot.h"
#include "CubeInventory.h"
#include "TechUtil.h"
#include "WinPlatform.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/TextRenderComponent.h"
#include "GameFramework/Character.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"

ACubeSlot::ACubeSlot()
{
	PrimaryActorTick.bCanEverTick = true;
	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	RootComponent = Root;
	Pedestal = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Pedestal"));
	Pedestal->SetupAttachment(Root);
	Pedestal->SetStaticMesh(TechUtil::CylinderMesh());
	Pedestal->SetRelativeScale3D(FVector(0.8f, 0.8f, 0.6f));
	Pedestal->SetRelativeLocation(FVector(0, 0, 30));
	PlacedCube = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PlacedCube"));
	PlacedCube->SetupAttachment(Root);
	PlacedCube->SetStaticMesh(TechUtil::CubeMesh());
	PlacedCube->SetRelativeScale3D(FVector(0.4f));
	PlacedCube->SetRelativeLocation(FVector(0, 0, 80));
	PlacedCube->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	PlacedCube->SetVisibility(false);
	Zone = CreateDefaultSubobject<UBoxComponent>(TEXT("Zone"));
	Zone->SetupAttachment(Root);
	Zone->SetBoxExtent(FVector(160, 160, 120));
	Zone->SetRelativeLocation(FVector(0, 0, 100));
	Zone->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
	Hint = CreateDefaultSubobject<UTextRenderComponent>(TEXT("Hint"));
	Hint->SetupAttachment(Root);
	Hint->SetRelativeLocation(FVector(0, 0, 160));
	Hint->SetHorizontalAlignment(EHTA_Center);
	Hint->SetWorldSize(30.f);
	Hint->SetTextRenderColor(FColor::White);
	Hint->SetText(FText::FromString(TEXT("E")));
	Hint->SetVisibility(false);
}

void ACubeSlot::BeginPlay()
{
	Super::BeginPlay();
	TechUtil::Paint(Pedestal, FLinearColor(0.25f, 0.25f, 0.3f), this);
	TechUtil::Paint(PlacedCube, FLinearColor(1.f, 0.6f, 0.1f), this);
	Zone->OnComponentBeginOverlap.AddDynamic(this, &ACubeSlot::OnEnter);
	Zone->OnComponentEndOverlap.AddDynamic(this, &ACubeSlot::OnLeave);
}

void ACubeSlot::OnEnter(UPrimitiveComponent*, AActor* Other, UPrimitiveComponent*, int32, bool, const FHitResult&)
{
	const ACharacter* Player = Cast<ACharacter>(Other);
	if (!Player || !Player->IsPlayerControlled()) return;
	bPlayerNear = true;
	Hint->SetVisibility(!bFilled);
}

void ACubeSlot::OnLeave(UPrimitiveComponent*, AActor* Other, UPrimitiveComponent*, int32)
{
	const ACharacter* Player = Cast<ACharacter>(Other);
	if (!Player || !Player->IsPlayerControlled()) return;
	bPlayerNear = false;
	Hint->SetVisibility(false);
}

void ACubeSlot::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	// E works only while the player is inside the zone.
	if (!bPlayerNear || bFilled) return;
	APlayerController* PC = UGameplayStatics::GetPlayerController(this, 0);
	if (PC && PC->WasInputKeyJustPressed(EKeys::E)) TryPlaceCube();
	// The hint always faces the camera.
	if (PC && PC->PlayerCameraManager)
	{
		const FVector ToCam = PC->PlayerCameraManager->GetCameraLocation() - Hint->GetComponentLocation();
		Hint->SetWorldRotation(FRotator(0.f, ToCam.Rotation().Yaw, 0.f));
	}
}

void ACubeSlot::TryPlaceCube()
{
	if (bFilled) return;                 // one cube per slot
	UCubeInventory* Inv = UCubeInventory::Get(this);
	if (!Inv || !Inv->UseCube())         // no cubes in the inventory
	{
		Hint->SetText(FText::FromString(TEXT("No cubes")));
		return;
	}
	bFilled = true;
	PlacedCube->SetVisibility(true);
	Hint->SetVisibility(false);
	if (Platform) Platform->SlotFilled();
}
