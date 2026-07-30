#pragma once

#include "CoreMinimal.h"
#include "CarnivalGameBase.h"
#include "RingTossGame.generated.h"

/**
 * Ring toss. The behaviour is all configuration: each peg is a settle-scoring
 * ScoreZone (bRequireSettle) whose PointsValue sets its difficulty, so no code
 * is needed beyond the shared base.
 */
UCLASS()
class PHYSICSCARNIVAL_API ARingTossGame : public ACarnivalGameBase
{
	GENERATED_BODY()
};
