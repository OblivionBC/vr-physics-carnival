#include "CarnivalScoreComponent.h"

UCarnivalScoreComponent::UCarnivalScoreComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UCarnivalScoreComponent::AddScore(int32 Points)
{
	Score += Points;
	OnScoreChanged.Broadcast(Score);
}

void UCarnivalScoreComponent::ResetScore()
{
	Score = 0;
	OnScoreChanged.Broadcast(Score);
}
