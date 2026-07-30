#include "WhackAMoleGame.h"
#include "PopTarget.h"
#include "TimerManager.h"

AWhackAMoleGame::AWhackAMoleGame()
{
	PrimaryActorTick.bCanEverTick = false;
}

void AWhackAMoleGame::BeginPlay()
{
	// Moles are AScoreZones — register them so the base wires their OnScored to scoring.
	for (APopTarget* Mole : Moles)
	{
		if (Mole)
		{
			ScoreZones.AddUnique(Mole);
		}
	}
	Super::BeginPlay(); // binds ScoreZones, then auto-calls StartGame()

	for (APopTarget* Mole : Moles)
	{
		if (Mole)
		{
			Mole->Hide(); // all down to start
		}
	}
}

void AWhackAMoleGame::StartGame()
{
	Super::StartGame();
	if (Moles.Num() > 0 && GetWorld())
	{
		GetWorldTimerManager().SetTimer(PopTimer, this, &AWhackAMoleGame::PopRandomMole, PopInterval, true);
	}
}

void AWhackAMoleGame::EndGame()
{
	Super::EndGame();
	GetWorldTimerManager().ClearTimer(PopTimer);
	GetWorldTimerManager().ClearTimer(DownTimer);
	for (APopTarget* Mole : Moles)
	{
		if (Mole)
		{
			Mole->Hide();
		}
	}
}

void AWhackAMoleGame::PopRandomMole()
{
	LowerCurrentMole(); // only one up at a time

	TArray<APopTarget*> Down;
	for (APopTarget* Mole : Moles)
	{
		if (Mole && Mole->IsDown())
		{
			Down.Add(Mole);
		}
	}
	if (Down.Num() == 0)
	{
		return;
	}

	CurrentMole = Down[FMath::RandRange(0, Down.Num() - 1)];
	CurrentMole->Show();
	GetWorldTimerManager().SetTimer(DownTimer, this, &AWhackAMoleGame::LowerCurrentMole, MoleUpTime, false);
}

void AWhackAMoleGame::LowerCurrentMole()
{
	if (CurrentMole && !CurrentMole->IsDown()) // still up (not already whacked)
	{
		CurrentMole->Hide();
	}
	CurrentMole = nullptr;
}
