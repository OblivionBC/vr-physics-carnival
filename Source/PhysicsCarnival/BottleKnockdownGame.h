#pragma once

#include "CoreMinimal.h"
#include "CarnivalGameBase.h"
#include "BottleKnockdownGame.generated.h"

/**
 * A stack of physics bottles. Each bottle scores once when it drops more than
 * DropDistance below where it started (knocked off the stand). Reuses the base's
 * score component + reset; the only new logic is the fall check in Tick.
 */
UCLASS()
class PHYSICSCARNIVAL_API ABottleKnockdownGame : public ACarnivalGameBase
{
	GENERATED_BODY()

public:
	ABottleKnockdownGame();

	virtual void ResetGame() override;

	/** Assign the bottle actors (physics meshes) in the editor. */
	UPROPERTY(EditInstanceOnly, BlueprintReadWrite, Category = "Carnival|Bottles")
	TArray<AActor*> Bottles;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Carnival|Bottles")
	int32 PointsPerBottle = 50;

	/** How far (cm) a bottle must fall from its start height to count as knocked down. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Carnival|Bottles")
	float DropDistance = 20.0f;

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

private:
	void CaptureStartHeights();

	TArray<float> StartZ;      // start world Z per bottle
	TArray<bool> Counted;      // already scored this round
	TArray<FTransform> StartXf; // for reset
};
