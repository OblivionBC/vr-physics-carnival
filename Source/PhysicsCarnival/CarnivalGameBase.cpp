#include "CarnivalGameBase.h"
#include "Components/SceneComponent.h"
#include "CarnivalScoreComponent.h"
#include "ScoreZone.h"
#include "ProjectileRack.h"

ACarnivalGameBase::ACarnivalGameBase()
{
	PrimaryActorTick.bCanEverTick = false;
	SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("Root")));
	ScoreComponent = CreateDefaultSubobject<UCarnivalScoreComponent>(TEXT("Score"));
}

void ACarnivalGameBase::BeginPlay()
{
	Super::BeginPlay();
	for (AScoreZone* Zone : ScoreZones)
	{
		if (Zone)
		{
			Zone->OnScored.AddDynamic(this, &ACarnivalGameBase::HandleZoneScored);
		}
	}
	StartGame(); // ponytail: auto-start so MVP scores without extra wiring; call StartGame/EndGame yourself if you add a session flow
}

void ACarnivalGameBase::HandleZoneScored(AScoreZone* Zone, int32 Points, AActor* ScoringActor)
{
	if (State == ECarnivalGameState::Active)
	{
		OnScored(Zone, Points, ScoringActor);
	}
}

void ACarnivalGameBase::OnScored(AScoreZone* /*Zone*/, int32 Points, AActor* /*ScoringActor*/)
{
	// Default rule: award the zone's points as-is. Subclasses override to adjust or veto.
	if (ScoreComponent)
	{
		ScoreComponent->AddScore(Points);
	}
}

void ACarnivalGameBase::StartGame()
{
	State = ECarnivalGameState::Active;
}

void ACarnivalGameBase::ResetGame()
{
	if (ScoreComponent)
	{
		ScoreComponent->ResetScore();
	}
	if (Rack)
	{
		Rack->Refill();
	}
	State = ECarnivalGameState::Active;
}

void ACarnivalGameBase::EndGame()
{
	State = ECarnivalGameState::Complete;
}
