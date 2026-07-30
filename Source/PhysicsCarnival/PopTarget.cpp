#include "PopTarget.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"

APopTarget::APopTarget()
{
	// The inherited Trigger box (from AScoreZone) is the root; the mesh is visual only.
	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	Mesh->SetupAttachment(Trigger);
	Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void APopTarget::BeginPlay()
{
	Super::BeginPlay();
	HomeLocation = GetActorLocation();
	if (Mesh)
	{
		DynMat = Mesh->CreateDynamicMaterialInstance(0);
	}
	if (bRiseFromHole)
	{
		// Start sunk in the hole; the placed spot is the raised pose.
		UpLoc = HomeLocation;
		DownLoc = HomeLocation - FVector(0.f, 0.f, RaiseHeight);
		bRaised = false;
		bDown = true;
		SetActorLocation(DownLoc);
		Trigger->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		SetActorTickEnabled(true);
	}
	else if (DriftAmplitude > 0.f)
	{
		SetActorTickEnabled(true);
	}
}

void APopTarget::Tick(float DeltaSeconds)
{
	// Skip Super::Tick — the base's settle logic would disable ticking and freeze us.
	if (bRiseFromHole)
	{
		const FVector Target = bRaised ? UpLoc : DownLoc;
		SetActorLocation(FMath::VInterpTo(GetActorLocation(), Target, DeltaSeconds, RaiseSpeed));
		return;
	}
	if (DriftAmplitude > 0.f && !bDown)
	{
		DriftPhase += DeltaSeconds * DriftSpeed;
		const FVector Offset = GetActorRightVector() * (FMath::Sin(DriftPhase) * DriftAmplitude);
		SetActorLocation(HomeLocation + Offset);
	}
}

void APopTarget::Score(AActor* Other)
{
	Super::Score(Other);
	if (PopSound)
	{
		UGameplayStatics::PlaySoundAtLocation(this, PopSound, GetActorLocation());
	}

	if (Reaction == ETargetReaction::Flash)
	{
		// Ducks: blink a colour and keep moving instead of vanishing.
		if (DynMat)
		{
			DynMat->SetVectorParameterValue(FlashParam, FlashColor);
		}
		GetWorldTimerManager().SetTimer(FlashTimer, this, &APopTarget::EndFlash, FlashDuration, false);
		return;
	}

	Hide();
	if (bRespawnAfterHit)
	{
		GetWorldTimerManager().SetTimer(RespawnTimer, this, &APopTarget::Show, RespawnDelay, false);
	}
}

void APopTarget::EndFlash()
{
	if (DynMat)
	{
		DynMat->SetVectorParameterValue(FlashParam, BaseColor);
	}
}

void APopTarget::Show()
{
	bDown = false;
	if (bRiseFromHole)
	{
		bRaised = true; // Tick lerps it up
		Trigger->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
		return;
	}
	Mesh->SetVisibility(true, true);
	Trigger->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
}

void APopTarget::Hide()
{
	bDown = true;
	if (bRiseFromHole)
	{
		bRaised = false; // Tick lerps it back down
		Trigger->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		return;
	}
	Mesh->SetVisibility(false, true);
	Trigger->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}
