#include "CarnivalGameBase.h"
#include "Components/SceneComponent.h"
#include "Components/TextRenderComponent.h"
#include "Components/BoxComponent.h"
#include "GameFramework/Pawn.h"
#include "CarnivalScoreComponent.h"
#include "ScoreZone.h"
#include "PopTarget.h"
#include "ProjectileRack.h"
#include "Kismet/GameplayStatics.h"

ACarnivalGameBase::ACarnivalGameBase()
{
	PrimaryActorTick.bCanEverTick = false;
	SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("Root")));
	ScoreComponent = CreateDefaultSubobject<UCarnivalScoreComponent>(TEXT("Score"));

	// World-space score panel (VR-friendly; no UMG needed).
	ScoreDisplay = CreateDefaultSubobject<UTextRenderComponent>(TEXT("ScoreDisplay"));
	ScoreDisplay->SetupAttachment(RootComponent);
	ScoreDisplay->SetRelativeLocation(FVector(0.f, 0.f, 150.f));
	ScoreDisplay->SetHorizontalAlignment(EHTA_Center);
	ScoreDisplay->SetVerticalAlignment(EVRTA_TextCenter);
	ScoreDisplay->SetWorldSize(20.f);
	ScoreDisplay->SetText(FText::FromString(TEXT("Score: 0\nBest: 0\n(poke to reset)")));

	// Poke-to-reset volume, co-located with the panel.
	ResetTrigger = CreateDefaultSubobject<UBoxComponent>(TEXT("ResetTrigger"));
	ResetTrigger->SetupAttachment(ScoreDisplay);
	ResetTrigger->SetBoxExtent(FVector(10.f, 80.f, 40.f));
	ResetTrigger->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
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
	if (ScoreComponent)
	{
		ScoreComponent->OnScoreChanged.AddDynamic(this, &ACarnivalGameBase::UpdateScoreDisplay);
	}
	if (ResetTrigger)
	{
		ResetTrigger->OnComponentBeginOverlap.AddDynamic(this, &ACarnivalGameBase::OnResetOverlap);
	}
	UpdateScoreDisplay(ScoreComponent ? ScoreComponent->GetScore() : 0);
	StartGame(); // ponytail: auto-start so MVP scores without extra wiring; call StartGame/EndGame yourself if you add a session flow
}

void ACarnivalGameBase::UpdateScoreDisplay(int32 NewScore)
{
	if (ScoreDisplay && ScoreComponent)
	{
		ScoreDisplay->SetText(FText::FromString(FString::Printf(
			TEXT("Score: %d\nBest: %d\n(poke to reset)"), NewScore, ScoreComponent->GetHighScore())));
	}
}

void ACarnivalGameBase::OnResetOverlap(UPrimitiveComponent*, AActor* Other, UPrimitiveComponent*, int32, bool, const FHitResult&)
{
	// Player's hand only (not thrown props), and debounce so one poke = one reset.
	const float Now = GetWorld() ? GetWorld()->GetTimeSeconds() : 0.f;
	if (Cast<APawn>(Other) && Now - LastResetTime > 1.0f)
	{
		LastResetTime = Now;
		ResetGame();
	}
}

void ACarnivalGameBase::HandleZoneScored(AScoreZone* Zone, int32 Points, AActor* ScoringActor)
{
	if (State == ECarnivalGameState::Active)
	{
		OnScored(Zone, Points, ScoringActor);
	}
}

void ACarnivalGameBase::OnScored_Implementation(AScoreZone* Zone, int32 Points, AActor* ScoringActor)
{
	// Default rule: award the zone's points as-is. Subclasses override to adjust or veto.
	if (ScoreComponent)
	{
		ScoreComponent->AddScore(Points);
	}
	if (ScoreSound)
	{
		const FVector Loc = ScoringActor ? ScoringActor->GetActorLocation()
			: (Zone ? Zone->GetActorLocation() : GetActorLocation());
		UGameplayStatics::PlaySoundAtLocation(this, ScoreSound, Loc);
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
	// Restore popped targets (balloons/ducks/moles) and let props score again.
	for (AScoreZone* Zone : ScoreZones)
	{
		if (!Zone)
		{
			continue;
		}
		Zone->ClearTracking();
		if (APopTarget* Target = Cast<APopTarget>(Zone))
		{
			Target->Show();
		}
	}
	State = ECarnivalGameState::Active;
}

void ACarnivalGameBase::EndGame()
{
	State = ECarnivalGameState::Complete;
}
