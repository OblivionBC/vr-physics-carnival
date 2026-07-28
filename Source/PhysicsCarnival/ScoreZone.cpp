#include "ScoreZone.h"
#include "GrabbableProp.h"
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
	const AGrabbableProp* Prop = Cast<AGrabbableProp>(Other);
	if (!Prop)
	{
		return false;
	}
	return RequiredPropTag.IsNone() || Prop->PropTag == RequiredPropTag;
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

	// Immediate mode: must actually be moving (a thrown prop, not one placed by hand).
	if (Other->GetVelocity().Size() > SettleSpeedThreshold)
	{
		Score(Other);
	}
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
