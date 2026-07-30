#include "HoopTossGame.h"

void AHoopTossGame::OnScored_Implementation(AScoreZone* Zone, int32 Points, AActor* ScoringActor)
{
	// Veto unless the ball is actually falling through (negative Z = downward).
	if (ScoringActor && ScoringActor->GetVelocity().Z <= -MinDownwardSpeed)
	{
		Super::OnScored_Implementation(Zone, Points, ScoringActor);
	}
}
