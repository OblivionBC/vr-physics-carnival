#include "RingTossGame.h"

void ARingTossGame::OnScored(AScoreZone* Zone, int32 Points, AActor* ScoringActor)
{
	// Nothing special yet — the peg's own PointsValue + bRequireSettle does the work.
	// This override exists as the extension point for e.g. streak bonuses.
	Super::OnScored(Zone, Points, ScoringActor);
}
