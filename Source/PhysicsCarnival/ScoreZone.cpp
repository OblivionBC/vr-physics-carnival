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

	// Immediate mode: contact scores (a thrown dart, a swung mallet, a bullet). A held
	// mallet reports ~0 velocity, so no speed gate here — the settle path handles rest-scoring.
	Score(Other);
}

void AScoreZone::OnEndOverlap(UPrimitiveComponent*, AActor* Other, UPrimitiveComponent*, int32)
{
	Pending.Remove(Other);
	Scored.Remove(Other); // left the zone — it may score again next time
	if (Pending.Num() == 0)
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
