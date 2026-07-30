#pragma once

#include "CoreMinimal.h"
#include "ScoreZone.h"
#include "PopTarget.generated.h"

class UStaticMeshComponent;
class USoundBase;

/**
 * A visible ScoreZone that reacts when hit: plays a pop sound and hides, with
 * optional auto-respawn and optional side-to-side drift. One actor covers
 * balloons (respawn), ducks (drift), and moles (Show/Hide driven by the game).
 * The box Trigger does the detection; the mesh is visual only (no collision).
 */
UCLASS()
class PHYSICSCARNIVAL_API APopTarget : public AScoreZone
{
	GENERATED_BODY()

public:
	APopTarget();

	/** Make the target visible and hittable again (used by whack-a-mole + respawn). */
	UFUNCTION(BlueprintCallable, Category = "Carnival|Target")
	void Show();

	/** Hide + disable the trigger (down state). */
	UFUNCTION(BlueprintCallable, Category = "Carnival|Target")
	void Hide();

	UFUNCTION(BlueprintPure, Category = "Carnival|Target")
	bool IsDown() const { return bDown; }

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Carnival|Target")
	UStaticMeshComponent* Mesh;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Carnival|Target")
	USoundBase* PopSound;

	/** Reappear after being hit (balloons/ducks). Off = stay down (moles: game-driven). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Carnival|Target")
	bool bRespawnAfterHit = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Carnival|Target")
	float RespawnDelay = 2.0f;

	/** Sideways drift for moving targets (duck shoot). 0 = stationary. cm. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Carnival|Target")
	float DriftAmplitude = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Carnival|Target")
	float DriftSpeed = 1.0f;

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;
	virtual void Score(AActor* Other) override;

private:
	FVector HomeLocation;
	float DriftPhase = 0.0f;
	bool bDown = false;
	FTimerHandle RespawnTimer;
};
