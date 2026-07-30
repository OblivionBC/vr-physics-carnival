#include "CarnivalScoreComponent.h"
#include "CarnivalSaveGame.h"
#include "Kismet/GameplayStatics.h"

namespace { const TCHAR* CarnivalSaveSlot = TEXT("CarnivalScores"); }

UCarnivalScoreComponent::UCarnivalScoreComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UCarnivalScoreComponent::BeginPlay()
{
	Super::BeginPlay();
	// Load this stall's persisted best (if it has a SaveId).
	if (!SaveId.IsNone())
	{
		if (UCarnivalSaveGame* Save = Cast<UCarnivalSaveGame>(UGameplayStatics::LoadGameFromSlot(CarnivalSaveSlot, 0)))
		{
			if (const int32* Found = Save->HighScores.Find(SaveId))
			{
				HighScore = *Found;
			}
		}
	}
}

void UCarnivalScoreComponent::AddScore(int32 Points)
{
	Score += Points;
	if (Score > HighScore)
	{
		HighScore = Score;
		PersistHighScore();
	}
	OnScoreChanged.Broadcast(Score);
}

void UCarnivalScoreComponent::ResetScore()
{
	Score = 0;
	OnScoreChanged.Broadcast(Score); // HighScore intentionally survives a reset
}

void UCarnivalScoreComponent::PersistHighScore()
{
	if (SaveId.IsNone())
	{
		return;
	}
	UCarnivalSaveGame* Save = Cast<UCarnivalSaveGame>(UGameplayStatics::LoadGameFromSlot(CarnivalSaveSlot, 0));
	if (!Save)
	{
		Save = Cast<UCarnivalSaveGame>(UGameplayStatics::CreateSaveGameObject(UCarnivalSaveGame::StaticClass()));
	}
	if (Save)
	{
		Save->HighScores.Add(SaveId, HighScore);
		UGameplayStatics::SaveGameToSlot(Save, CarnivalSaveSlot, 0);
	}
}
