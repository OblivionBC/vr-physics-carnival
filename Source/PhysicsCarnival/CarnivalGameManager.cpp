#include "CarnivalGameManager.h"
#include "Components/SceneComponent.h"
#include "CarnivalGameBase.h"
#include "CarnivalScoreComponent.h"

ACarnivalGameManager::ACarnivalGameManager()
{
	PrimaryActorTick.bCanEverTick = false;
	SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("Root")));
}

void ACarnivalGameManager::BeginPlay()
{
	Super::BeginPlay();
	for (ACarnivalGameBase* Stall : Stalls)
	{
		if (Stall && Stall->ScoreComponent)
		{
			Stall->ScoreComponent->OnScoreChanged.AddDynamic(this, &ACarnivalGameManager::HandleStallScoreChanged);
		}
	}
	Recompute();
}

void ACarnivalGameManager::HandleStallScoreChanged(int32 /*NewScore*/)
{
	Recompute(); // simplest correct: re-sum all stalls, no per-stall delta bookkeeping
}

void ACarnivalGameManager::Recompute()
{
	int32 Sum = 0;
	for (const ACarnivalGameBase* Stall : Stalls)
	{
		if (Stall && Stall->ScoreComponent)
		{
			Sum += Stall->ScoreComponent->GetScore();
		}
	}
	if (Sum != TotalTickets)
	{
		TotalTickets = Sum;
		OnTicketsChanged.Broadcast(TotalTickets);
	}
}
