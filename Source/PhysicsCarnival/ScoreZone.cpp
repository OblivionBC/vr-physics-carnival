#include "ScoreZone.h"
#include "Components/BoxComponent.h"

AScoreZone::AScoreZone()
{
	// Only tick when we actually have to watch for settling.
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = false;

	Trigger = CreateDefaultSubobject<UBoxComponent>(TEXT("Trigger"));
	SetRootComponent(Trigger);
	Trigger->SetBoxExtent(FVector(25.f));
	Trigger->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
	Trigger->OnComponentBeginOverlap.AddDynamic(this, &AScoreZone::OnBeginOverlap);
	Trigger->OnComponentEndOverlap.AddDynamic(this, &AScoreZone::OnEndOverlap);
}

bool AScoreZone::IsValidProp(const AActor* Other) const
{
	if (!Other)
	{
		return false;
	}
	// Tag-based so anything (rings, darts, bullets) scores without a shared base class.
	return RequiredPropTag.IsNone() || Other->ActorHasTag(RequiredPropTag);
}

void AScoreZone::OnBeginOverlap(UPrimitiveComponent*, AActor* Other, UPrimitiveComponent*, int32, bool, const FHitResult&)
{
	if (!IsValidProp(Other) || Scored.Contains(Other))
	{
		return;
	}

	if (bRequireSettle)
	{
		Pending.Add(Other);
		SetActorTickEnabled(true);
		return;
	}

	// Contact scores. A held mallet reads ~0 velocity, so there's no speed gate here.
	Score(Other);
}

void AScoreZone::OnEndOverlap(UPrimitiveComponent*, AActor* Other, UPrimitiveComponent*, int32)
{
	Pending.Remove(Other);
	Scored.Remove(Other); // left the zone — it may score again next time
	// Only settle mode owns this tick; leave subclass ticks (ducks/moles) running.
	if (bRequireSettle && Pending.Num() == 0)
	{
		SetActorTickEnabled(false);
	}
}

void AScoreZone::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	for (auto It = Pending.CreateIterator(); It; ++It)
	{
		AActor* Prop = *It;
		if (!IsValid(Prop))
		{
			It.RemoveCurrent();
			continue;
		}
		if (Prop->GetVelocity().Size() <= SettleSpeedThreshold)
		{
			Score(Prop);
			It.RemoveCurrent(); // scored; wait for it to leave before it can score again
		}
	}

	if (Pending.Num() == 0)
	{
		SetActorTickEnabled(false);
	}
}

void AScoreZone::Score(AActor* Other)
{
	Scored.Add(Other);
	OnScored.Broadcast(this, PointsValue, Other);
}

void AScoreZone::ClearTracking()
{
	Pending.Empty();
	Scored.Empty();
}
