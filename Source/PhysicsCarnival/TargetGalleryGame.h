#pragma once

#include "CoreMinimal.h"
#include "CarnivalGameBase.h"
#include "TargetGalleryGame.generated.h"

/**
 * Generic "hit the targets" stall — no new rules. The base awards points and plays
 * ScoreSound; APopTargets do the reacting. Configure per game in the editor by
 * putting the targets in ScoreZones:
 *   Balloon dart : APopTargets, RequiredPropTag "Dart",   bRespawnAfterHit = true
 *   Duck shoot   : APopTargets, RequiredPropTag "Bullet", DriftAmplitude > 0
 *   Shooting     : APopTargets, RequiredPropTag "Bullet", stationary
 */
UCLASS()
class PHYSICSCARNIVAL_API ATargetGalleryGame : public ACarnivalGameBase
{
	GENERATED_BODY()
};
