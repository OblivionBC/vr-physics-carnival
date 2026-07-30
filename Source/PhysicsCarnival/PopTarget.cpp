#include "PopTarget.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"

APopTarget::APopTarget()
{
	// Trigger (the box) is the root, created by AScoreZone's constructor which runs first.
	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	Mesh->SetupAttachment(Trigger);
	Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision); // visual only; the box detects hits
}

void APopTarget::BeginPlay()
{
	Super::BeginPlay();
	HomeLocation = GetActorLocation();
	if (DriftAmplitude > 0.f)
	{
		SetActorTickEnabled(true); // drift needs a steady tick
	}
}

void APopTarget::Tick(float DeltaSeconds)
{
	// Deliberately NOT calling Super::Tick: the base's settle logic disables ticking
	// when idle, which would freeze our drift. Pop targets score on contact, not settle.
	if (DriftAmplitude > 0.f && !bDown)
	{
		DriftPhase += DeltaSeconds * DriftSpeed;
		const FVector Offset = GetActorRightVector() * (FMath::Sin(DriftPhase) * DriftAmplitude);
		SetActorLocation(HomeLocation + Offset);
	}
}

void APopTarget::Score(AActor* Other)
{
	Super::Score(Other); // broadcasts OnScored -> stall awards points + plays ScoreSound
	if (PopSound)
	{
		UGameplayStatics::PlaySoundAtLocation(this, PopSound, GetActorLocation());
	}
	Hide();
	if (bRespawnAfterHit)
	{
		GetWorldTimerManager().SetTimer(RespawnTimer, this, &APopTarget::Show, RespawnDelay, false);
	}
}

void APopTarget::Show()
{
	bDown = false;
	Mesh->SetVisibility(true, true);
	Trigger->SetCollisionEnabled(ECollisionEnabled::QueryOnly); // overlaps back on
}

void APopTarget::Hide()
{
	bDown = true;
	Mesh->SetVisibility(false, true);
	Trigger->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}
