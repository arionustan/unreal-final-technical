#include "FloorButton.h"
#include "CubeContainer.h"
#include "TechUtil.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/Character.h"

AFloorButton::AFloorButton()
{
	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	RootComponent = Root;
	Base = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Base"));
	Base->SetupAttachment(Root);
	Base->SetStaticMesh(TechUtil::CylinderMesh());
	Base->SetRelativeScale3D(FVector(1.6f, 1.6f, 0.1f));
	Base->SetRelativeLocation(FVector(0, 0, 5));
	Cap = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Cap"));
	Cap->SetupAttachment(Root);
	Cap->SetStaticMesh(TechUtil::CylinderMesh());
	Cap->SetRelativeScale3D(FVector(1.2f, 1.2f, 0.12f));
	Cap->SetRelativeLocation(FVector(0, 0, 14));
	Cap->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Trigger = CreateDefaultSubobject<UBoxComponent>(TEXT("Trigger"));
	Trigger->SetupAttachment(Root);
	Trigger->SetBoxExtent(FVector(70, 70, 60));
	Trigger->SetRelativeLocation(FVector(0, 0, 60));
	Trigger->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
}

void AFloorButton::BeginPlay()
{
	Super::BeginPlay();
	TechUtil::Paint(Base, FLinearColor(0.1f, 0.1f, 0.12f), this);
	TechUtil::Paint(Cap, FLinearColor(1.f, 0.1f, 0.05f), this);
	Trigger->OnComponentBeginOverlap.AddDynamic(this, &AFloorButton::OnStep);
}

void AFloorButton::OnStep(UPrimitiveComponent*, AActor* Other, UPrimitiveComponent*, int32, bool, const FHitResult&)
{
	const ACharacter* Player = Cast<ACharacter>(Other);
	if (bPressed || !Player || !Player->IsPlayerControlled()) return;
	bPressed = true;
	Cap->SetRelativeLocation(FVector(0, 0, 8));            // pressed down
	TechUtil::Paint(Cap, FLinearColor(0.1f, 1.f, 0.2f), this); // red -> green
	if (Container) Container->Open();
}
