#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "CarnivalGameBase.generated.h"

class UCarnivalScoreComponent;
class AScoreZone;
class AProjectileRack;

UENUM(BlueprintType)
enum class ECarnivalGameState : uint8
{
	Idle,
	Active,
	Complete
};

/**
 * Abstract stall. Owns the score, wires its ScoreZones to it, and handles reset.
 * Subclasses (ring toss, etc.) override OnScored to add their own rules — the shared
 * grab/throw/score spine lives here so a new stall is only its rule, not plumbing.
 */
UCLASS(Abstract)
class PHYSICSCARNIVAL_API ACarnivalGameBase : public AActor
{
	GENERATED_BODY()

public:
	ACarnivalGameBase();

	UFUNCTION(BlueprintCallable, Category = "Carnival|Game")
	virtual void StartGame();

	UFUNCTION(BlueprintCallable, Category = "Carnival|Game")
	virtual void ResetGame();

	UFUNCTION(BlueprintCallable, Category = "Carnival|Game")
	virtual void EndGame();

	UFUNCTION(BlueprintPure, Category = "Carnival|Game")
	ECarnivalGameState GetState() const { return State; }

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Carnival|Game")
	UCarnivalScoreComponent* ScoreComponent;

	/** Assign this stall's scoring volumes in the editor. */
	UPROPERTY(EditInstanceOnly, BlueprintReadWrite, Category = "Carnival|Game")
	TArray<AScoreZone*> ScoreZones;

	/** Optional: the rack this stall resets on ResetGame. */
	UPROPERTY(EditInstanceOnly, BlueprintReadWrite, Category = "Carnival|Game")
	AProjectileRack* Rack;

protected:
	virtual void BeginPlay() override;

	/** Per-stall scoring rule. Base adds Points to the score; override to adjust/veto. */
	virtual void OnScored(AScoreZone* Zone, int32 Points, AActor* ScoringActor);

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Carnival|Game")
	ECarnivalGameState State = ECarnivalGameState::Idle;

private:
	// Dynamic-delegate target must be a UFUNCTION; it forwards to virtual OnScored.
	UFUNCTION()
	void HandleZoneScored(AScoreZone* Zone, int32 Points, AActor* ScoringActor);
};
