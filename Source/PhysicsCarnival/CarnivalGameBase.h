#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "CarnivalGameBase.generated.h"

class UCarnivalScoreComponent;
class AScoreZone;
class AProjectileRack;
class USoundBase;
class UTextRenderComponent;
class UBoxComponent;
class UPrimitiveComponent;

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

	/** Played at the scoring location on every successful score (all stalls). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Carnival|Feedback")
	USoundBase* ScoreSound;

	/** World-space "Score / Best" panel above the stall. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Carnival|UI")
	UTextRenderComponent* ScoreDisplay;

	/** Poke this (with a hand) to restart the stall. Co-located with the panel. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Carnival|UI")
	UBoxComponent* ResetTrigger;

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
	// Dynamic-delegate target must be a UFUNCTION; it forwards to virtual OnScored.
	UFUNCTION()
	void HandleZoneScored(AScoreZone* Zone, int32 Points, AActor* ScoringActor);

	// Refreshes the world-space panel; bound to ScoreComponent->OnScoreChanged.
	UFUNCTION()
	void UpdateScoreDisplay(int32 NewScore);

	// Hand pokes the panel -> ResetGame (debounced, players only).
	UFUNCTION()
	void OnResetOverlap(UPrimitiveComponent* OverlappedComp, AActor* Other, UPrimitiveComponent* OtherComp,
		int32 BodyIndex, bool bFromSweep, const FHitResult& Sweep);

	float LastResetTime = -100.f;
};
