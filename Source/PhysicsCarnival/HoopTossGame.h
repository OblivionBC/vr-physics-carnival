#pragma once

#include "CoreMinimal.h"
#include "CarnivalGameBase.h"
#include "HoopTossGame.generated.h"

/**
 * A ScoreZone sits just under the hoop. It only counts when the ball is travelling
 * downward through it — so a ball tossed up past the hoop and falling back doesn't
 * double-score, and an upward bump doesn't score at all.
 */
UCLASS()
class PHYSICSCARNIVAL_API AHoopTossGame : public ACarnivalGameBase
{
	GENERATED_BODY()

protected:
	virtual void OnScored_Implementation(AScoreZone* Zone, int32 Points, AActor* ScoringActor) override;

	/** How fast downward (cm/s) the ball must be moving to count as a clean pass. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Carnival|Hoop")
	float MinDownwardSpeed = 20.0f;
};
