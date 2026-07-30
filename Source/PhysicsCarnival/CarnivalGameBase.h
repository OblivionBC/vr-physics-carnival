#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "CarnivalGameBase.generated.h"

class UCarnivalScoreComponent;
class AScoreZone;
class AProjectileRack;
class USoundBase;
class UTextRenderComponent;

UENUM(BlueprintType)
enum class ECarnivalGameState : uint8
{
	Idle,
	Active,
	Complete
};

/**
 * Abstract stall. Owns the score, wires its ScoreZones to it, runs a timed round,
 * and shows time/score/best on a world panel. Reset is driven externally by an
 * ACarnivalResetButton. Subclasses override OnScored to add their own rule.
 */
UCLASS(Abstract)
class PHYSICSCARNIVAL_API ACarnivalGameBase : public AActor
{
	GENERATED_BODY()

public:
	ACarnivalGameBase();

	/** (Re)start a round: reset the clock, go Active. */
	UFUNCTION(BlueprintCallable, Category = "Carnival|Game")
	virtual void StartGame();

	/** Zero the score, restore targets, and start a fresh round. */
	UFUNCTION(BlueprintCallable, Category = "Carnival|Game")
	virtual void ResetGame();

	/** End the round; scoring stops and the panel shows the final score. */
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

	/** Round length in seconds, shown counting down on the panel; 0 = endless (no timer). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Carnival|Game")
	float RoundTime = 30.f;

	/** Played at the scoring location on every successful score (all stalls). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Carnival|Feedback")
	USoundBase* ScoreSound;

	/** Bell when a round (re)starts. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Carnival|Feedback")
	USoundBase* RoundStartSound;

	/** Bell when the timer runs out. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Carnival|Feedback")
	USoundBase* RoundEndSound;

	/** World-space "Time / Score / Best" panel above the stall. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Carnival|UI")
	UTextRenderComponent* ScoreDisplay;

protected:
	virtual void BeginPlay() override;

	/** Per-stall scoring rule — overridable in C++ or Blueprint. Base adds Points to the
	 *  score; override to adjust or veto, then call the parent to award. */
	UFUNCTION(BlueprintNativeEvent, Category = "Carnival|Game")
	void OnScored(AScoreZone* Zone, int32 Points, AActor* ScoringActor);
	virtual void OnScored_Implementation(AScoreZone* Zone, int32 Points, AActor* ScoringActor);

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Carnival|Game")
	ECarnivalGameState State = ECarnivalGameState::Idle;

private:
	// Dynamic-delegate targets must be UFUNCTIONs.
	UFUNCTION()
	void HandleZoneScored(AScoreZone* Zone, int32 Points, AActor* ScoringActor);

	UFUNCTION()
	void HandleScoreChanged(int32 NewScore);

	void RefreshDisplay();
	void TickRound();

	float RoundEndTime = 0.f;
	FTimerHandle RoundTimer;
};
