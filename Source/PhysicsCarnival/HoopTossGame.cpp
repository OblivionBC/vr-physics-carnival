#include "HoopTossGame.h"

void AHoopTossGame::OnScored(AScoreZone* Zone, int32 Points, AActor* ScoringActor)
{
	// Veto unless the ball is actually falling through (negative Z = downward).
	if (ScoringActor && ScoringActor->GetVelocity().Z <= -MinDownwardSpeed)
	{
		Super::OnScored(Zone, Points, ScoringActor);
	}
}
