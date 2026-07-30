#pragma once

#include "CoreMinimal.h"
#include "CarnivalGameBase.h"
#include "RingTossGame.generated.h"

/**
 * Rings settle around pegs. Peg difficulty = each peg's ScoreZone.PointsValue
 * (far pegs worth more), with bRequireSettle = true so a ring only scores once
 * it comes to rest on the peg — not while it's still bouncing off.
 */
UCLASS()
class PHYSICSCARNIVAL_API ARingTossGame : public ACarnivalGameBase
{
	GENERATED_BODY()

protected:
	// Ring toss keeps the default rule (award peg points). Hook left for special cases.
	virtual void OnScored_Implementation(AScoreZone* Zone, int32 Points, AActor* ScoringActor) override;
};
