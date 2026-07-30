#include "GrabbableProp.h"
#include "Components/StaticMeshComponent.h"

AGrabbableProp::AGrabbableProp()
{
	PrimaryActorTick.bCanEverTick = false;

	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	SetRootComponent(Mesh);
	Mesh->SetSimulatePhysics(true);
	Mesh->SetCollisionProfileName(TEXT("PhysicsActor"));
	// StaticMeshComponent defaults this off — without it, ScoreZones never see the prop.
	Mesh->SetGenerateOverlapEvents(true);
	// Don't ricochet off the player's hands/body on release (a common "weird throw" cause).
	Mesh->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
}

void AGrabbableProp::BeginPlay()
{
	Super::BeginPlay();
	SpawnTransform = GetActorTransform();
	// Register PropTag as an actor Tag so tag-based ScoreZones match this prop.
	if (!PropTag.IsNone())
	{
		Tags.AddUnique(PropTag);
	}
}

void AGrabbableProp::ResetToSpawn()
{
	if (Mesh->IsSimulatingPhysics())
	{
		Mesh->SetPhysicsLinearVelocity(FVector::ZeroVector);
		Mesh->SetPhysicsAngularVelocityInDegrees(FVector::ZeroVector);
	}
	SetActorTransform(SpawnTransform, false, nullptr, ETeleportType::ResetPhysics);
}
