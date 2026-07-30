#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "CarnivalSaveGame.generated.h"

/** Persisted best score per stall, keyed by each score component's SaveId. */
UCLASS()
class PHYSICSCARNIVAL_API UCarnivalSaveGame : public USaveGame
{
	GENERATED_BODY()

public:
	UPROPERTY()
	TMap<FName, int32> HighScores;
};
