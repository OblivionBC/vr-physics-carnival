#include "BottleKnockdownGame.h"
#include "CarnivalScoreComponent.h"
#include "Components/PrimitiveComponent.h"

ABottleKnockdownGame::ABottleKnockdownGame()
{
	PrimaryActorTick.bCanEverTick = true;
}

void ABottleKnockdownGame::BeginPlay()
{
	Super::BeginPlay();
	CaptureStartHeights();
}

void ABottleKnockdownGame::CaptureStartHeights()
{
	StartZ.SetNum(Bottles.Num());
	StartXf.SetNum(Bottles.Num());
	Counted.Init(false, Bottles.Num());
	for (int32 i = 0; i < Bottles.Num(); ++i)
	{
		if (Bottles[i])
		{
			StartZ[i] = Bottles[i]->GetActorLocation().Z;
			StartXf[i] = Bottles[i]->GetActorTransform();
		}
	}
}

void ABottleKnockdownGame::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (GetState() != ECarnivalGameState::Active)
	{
		return;
	}

	for (int32 i = 0; i < Bottles.Num(); ++i)
	{
		if (Counted[i] || !IsValid(Bottles[i]))
		{
			continue;
		}
		if (StartZ[i] - Bottles[i]->GetActorLocation().Z >= DropDistance)
		{
			Counted[i] = true;
			if (ScoreComponent)
			{
				ScoreComponent->AddScore(PointsPerBottle);
			}
		}
	}
}

void ABottleKnockdownGame::ResetGame()
{
	Super::ResetGame(); // zeroes score
	for (int32 i = 0; i < Bottles.Num(); ++i)
	{
		if (!IsValid(Bottles[i]))
		{
			continue;
		}
		if (UPrimitiveComponent* Prim = Cast<UPrimitiveComponent>(Bottles[i]->GetRootComponent()))
		{
			if (Prim->IsSimulatingPhysics())
			{
				Prim->SetPhysicsLinearVelocity(FVector::ZeroVector);
				Prim->SetPhysicsAngularVelocityInDegrees(FVector::ZeroVector);
			}
		}
		Bottles[i]->SetActorTransform(StartXf[i], false, nullptr, ETeleportType::ResetPhysics);
		Counted[i] = false;
	}
}
