#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ScoreZone.generated.h"

class UBoxComponent;
class UPrimitiveComponent;
class AScoreZone;

// Which zone fired, points, and the prop that triggered it (so stalls can add rules,
// e.g. hoop = downward-only, ring toss = scale by peg).
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnScored, AScoreZone*, Zone, int32, Points, AActor*, ScoringActor);

/**
 * Trigger volume that scores when a valid prop enters (and optionally settles).
 * ARingTossGame uses bRequireSettle so a ring must come to rest on the peg.
 */
UCLASS()
class PHYSICSCARNIVAL_API AScoreZone : public AActor
{
	GENERATED_BODY()

public:
	AScoreZone();

	UPROPERTY(BlueprintAssignable, Category = "Carnival|Score")
	FOnScored OnScored;

	/** Points awarded per valid prop. Peg difficulty = set this higher on far pegs. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Carnival|Score")
	int32 PointsValue = 100;

	/** NAME_None accepts anything; otherwise the scoring actor must carry this as an
	 *  actor Tag. AGrabbableProp registers its PropTag automatically; tag the VR
	 *  template's projectile "Bullet" (or a dart "Dart") to make it score here. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Carnival|Score")
	FName RequiredPropTag;

	/** If true, only score once the prop stops moving inside the zone (ring-on-peg). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Carnival|Score")
	bool bRequireSettle = false;

	/** Speed (cm/s) below which a prop counts as "settled". */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Carnival|Score")
	float SettleSpeedThreshold = 5.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Carnival|Score")
	UBoxComponent* Trigger;

	/** Clears pending/scored tracking so props can score again (used on game reset). */
	void ClearTracking();

protected:
	virtual void Tick(float DeltaSeconds) override;

	UFUNCTION()
	void OnBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* Other, UPrimitiveComponent* OtherComp,
		int32 BodyIndex, bool bFromSweep, const FHitResult& Sweep);

	UFUNCTION()
	void OnEndOverlap(UPrimitiveComponent* OverlappedComp, AActor* Other, UPrimitiveComponent* OtherComp,
		int32 BodyIndex);

	// Records Other and broadcasts OnScored. Override to add a reaction (see APopTarget).
	virtual void Score(AActor* Other);

private:
	bool IsValidProp(const AActor* Other) const;

	// Props sitting in the zone that we're waiting to settle (only used if bRequireSettle).
	UPROPERTY(Transient)
	TSet<AActor*> Pending;

	// Already scored this visit; cleared when the prop leaves. Prevents double-count.
	UPROPERTY(Transient)
	TSet<AActor*> Scored;
};
