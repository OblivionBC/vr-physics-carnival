#include "ProjectileRack.h"
#include "Components/SceneComponent.h"
#include "GrabbableProp.h"

AProjectileRack::AProjectileRack()
{
	PrimaryActorTick.bCanEverTick = false;
	SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("Root")));
}

void AProjectileRack::BeginPlay()
{
	Super::BeginPlay();
	Spawned.SetNum(SpawnTransforms.Num());
	Refill();
}

void AProjectileRack::Refill()
{
	if (!PropClass || !GetWorld())
	{
		return;
	}
	Spawned.SetNum(SpawnTransforms.Num()); // stay in sync if slots changed

	for (int32 i = 0; i < SpawnTransforms.Num(); ++i)
	{
		if (IsValid(Spawned[i]))
		{
			continue; // slot still occupied
		}
		const FTransform World = SpawnTransforms[i] * GetActorTransform();
		Spawned[i] = GetWorld()->SpawnActor<AGrabbableProp>(PropClass, World);
	}
}
