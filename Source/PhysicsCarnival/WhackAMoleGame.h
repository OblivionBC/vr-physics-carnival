#pragma once

#include "CoreMinimal.h"
#include "CarnivalGameBase.h"
#include "WhackAMoleGame.generated.h"

class APopTarget;

/**
 * Raises one random mole (APopTarget) at a time on a timer; hitting it scores and
 * drops it, otherwise it drops after MoleUpTime. Moles are auto-registered as the
 * base's ScoreZones so a hit flows through the shared scoring + ScoreSound.
 * Hit them with a grabbed prop tagged to match each mole's RequiredPropTag (e.g. "Mallet").
 */
UCLASS()
class PHYSICSCARNIVAL_API AWhackAMoleGame : public ACarnivalGameBase
{
	GENERATED_BODY()

public:
	AWhackAMoleGame();

	virtual void StartGame() override;
	virtual void EndGame() override;

	/** The moles. Assign in the editor; they double as this stall's ScoreZones. */
	UPROPERTY(EditInstanceOnly, BlueprintReadWrite, Category = "Carnival|Mole")
	TArray<APopTarget*> Moles;

	/** Seconds between mole pops. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Carnival|Mole")
	float PopInterval = 1.2f;

	/** How long a mole stays up if not hit. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Carnival|Mole")
	float MoleUpTime = 1.5f;

protected:
	virtual void BeginPlay() override;

private:
	void PopRandomMole();
	void LowerCurrentMole();

	FTimerHandle PopTimer;
	FTimerHandle DownTimer;

	UPROPERTY(Transient)
	APopTarget* CurrentMole = nullptr;
};
