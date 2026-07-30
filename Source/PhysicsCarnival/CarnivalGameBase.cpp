#include "CarnivalGameBase.h"
#include "Components/SceneComponent.h"
#include "Components/TextRenderComponent.h"
#include "CarnivalScoreComponent.h"
#include "ScoreZone.h"
#include "PopTarget.h"
#include "ProjectileRack.h"
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"

ACarnivalGameBase::ACarnivalGameBase()
{
	PrimaryActorTick.bCanEverTick = false;
	SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("Root")));
	ScoreComponent = CreateDefaultSubobject<UCarnivalScoreComponent>(TEXT("Score"));

	ScoreDisplay = CreateDefaultSubobject<UTextRenderComponent>(TEXT("ScoreDisplay"));
	ScoreDisplay->SetupAttachment(RootComponent);
	ScoreDisplay->SetRelativeLocation(FVector(0.f, 0.f, 150.f));
	ScoreDisplay->SetHorizontalAlignment(EHTA_Center);
	ScoreDisplay->SetVerticalAlignment(EVRTA_TextCenter);
	ScoreDisplay->SetWorldSize(20.f);
	ScoreDisplay->SetText(FText::FromString(TEXT("Score: 0")));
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
		ScoreComponent->OnScoreChanged.AddDynamic(this, &ACarnivalGameBase::HandleScoreChanged);
	}
	StartGame();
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
	// Subclasses override to adjust or veto before awarding.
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

void ACarnivalGameBase::HandleScoreChanged(int32 /*NewScore*/)
{
	RefreshDisplay();
}

void ACarnivalGameBase::RefreshDisplay()
{
	if (!ScoreDisplay || !ScoreComponent)
	{
		return;
	}
	const int32 Score = ScoreComponent->GetScore();
	const int32 Best = ScoreComponent->GetHighScore();

	FString Text;
	if (State == ECarnivalGameState::Complete)
	{
		Text = FString::Printf(TEXT("TIME!\nScore: %d\nBest: %d"), Score, Best);
	}
	else if (RoundTime > 0.f)
	{
		const float Now = GetWorld() ? GetWorld()->GetTimeSeconds() : 0.f;
		const int32 Remaining = FMath::Max(0, FMath::CeilToInt(RoundEndTime - Now));
		Text = FString::Printf(TEXT("Time: %d\nScore: %d\nBest: %d"), Remaining, Score, Best);
	}
	else
	{
		Text = FString::Printf(TEXT("Score: %d\nBest: %d"), Score, Best);
	}
	ScoreDisplay->SetText(FText::FromString(Text));
}

void ACarnivalGameBase::TickRound()
{
	if (State != ECarnivalGameState::Active)
	{
		return;
	}
	const float Now = GetWorld() ? GetWorld()->GetTimeSeconds() : 0.f;
	if (Now >= RoundEndTime)
	{
		EndGame();
	}
	else
	{
		RefreshDisplay();
	}
}

void ACarnivalGameBase::StartGame()
{
	State = ECarnivalGameState::Active;
	if (RoundTime > 0.f && GetWorld())
	{
		RoundEndTime = GetWorld()->GetTimeSeconds() + RoundTime;
		GetWorldTimerManager().SetTimer(RoundTimer, this, &ACarnivalGameBase::TickRound, 0.25f, true);
	}
	RefreshDisplay();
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
	StartGame();
	if (RoundStartSound)
	{
		UGameplayStatics::PlaySoundAtLocation(this, RoundStartSound, GetActorLocation());
	}
}

void ACarnivalGameBase::EndGame()
{
	State = ECarnivalGameState::Complete;
	GetWorldTimerManager().ClearTimer(RoundTimer);
	RefreshDisplay();
	if (RoundEndSound)
	{
		UGameplayStatics::PlaySoundAtLocation(this, RoundEndSound, GetActorLocation());
	}
}
