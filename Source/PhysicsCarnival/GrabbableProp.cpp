#include "GrabbableProp.h"
#include "GraspInteractionComponent.h"
#include "Components/StaticMeshComponent.h"

AGrabbableProp::AGrabbableProp()
{
	PrimaryActorTick.bCanEverTick = false;

	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	SetRootComponent(Mesh);
	Mesh->SetSimulatePhysics(true);
	Mesh->SetCollisionProfileName(TEXT("PhysicsActor"));

	Grasp = CreateDefaultSubobject<UGraspInteractionComponent>(TEXT("Grasp"));
}

void AGrabbableProp::BeginPlay()
{
	Super::BeginPlay();
	SpawnTransform = GetActorTransform();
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
