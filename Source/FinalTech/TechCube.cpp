#include "TechCube.h"
#include "CubeInventory.h"
#include "TechUtil.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/Character.h"

ATechCube::ATechCube()
{
	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	RootComponent = Mesh;
	Mesh->SetStaticMesh(TechUtil::CubeMesh());
	Mesh->SetRelativeScale3D(FVector(0.4f));
	Mesh->SetSimulatePhysics(true);
	Mesh->SetCollisionProfileName(TEXT("PhysicsActor"));

	PickupSphere = CreateDefaultSubobject<USphereComponent>(TEXT("PickupSphere"));
	PickupSphere->SetupAttachment(Mesh);
	PickupSphere->SetSphereRadius(150.f); // in local space of a 0.4 scaled mesh = 60 units in the world
	PickupSphere->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
}

void ATechCube::BeginPlay()
{
	Super::BeginPlay();
	TechUtil::Paint(Mesh, Color, this);
	PickupSphere->OnComponentBeginOverlap.AddDynamic(this, &ATechCube::OnPickup);
}

void ATechCube::OnPickup(UPrimitiveComponent*, AActor* Other, UPrimitiveComponent*, int32, bool, const FHitResult&)
{
	// Only the player character can collect.
	const ACharacter* Player = Cast<ACharacter>(Other);
	if (!Player || !Player->IsPlayerControlled()) return;
	if (UCubeInventory* Inv = UCubeInventory::Get(this)) Inv->AddCube();
	Destroy();
}
