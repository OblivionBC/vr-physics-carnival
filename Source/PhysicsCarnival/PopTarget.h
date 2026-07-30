#pragma once

#include "CoreMinimal.h"
#include "ScoreZone.h"
#include "PopTarget.generated.h"

class UStaticMeshComponent;
class USoundBase;
class UMaterialInstanceDynamic;

UENUM(BlueprintType)
enum class ETargetReaction : uint8
{
	Hide,  // vanish when hit (balloons, moles)
	Flash  // flash a colour and keep going (ducks)
};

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

	/** What happens when hit. Hide = vanish (+ optional respawn); Flash = keep going, blink a colour. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Carnival|Target")
	ETargetReaction Reaction = ETargetReaction::Hide;

	/** Flash colour + the material vector parameter to drive (material must expose that param). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Carnival|Target")
	FLinearColor FlashColor = FLinearColor::Red;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Carnival|Target")
	FLinearColor BaseColor = FLinearColor::White;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Carnival|Target")
	FName FlashParam = TEXT("Color");

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Carnival|Target")
	float FlashDuration = 0.15f;

	/** Whack-a-mole mode: start sunk below the placed spot and lerp up/down on Show/Hide. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Carnival|Target")
	bool bRiseFromHole = false;

	/** How far below the placed location the target sinks when down (cm). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Carnival|Target")
	float RaiseHeight = 80.f;

	/** Rise/lower interpolation speed (higher = snappier). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Carnival|Target")
	float RaiseSpeed = 8.f;

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;
	virtual void Score(AActor* Other) override;

private:
	void EndFlash();

	FVector HomeLocation;
	FVector UpLoc;
	FVector DownLoc;
	bool bRaised = false;
	float DriftPhase = 0.0f;
	bool bDown = false;
	FTimerHandle RespawnTimer;
	FTimerHandle FlashTimer;

	UPROPERTY(Transient)
	UMaterialInstanceDynamic* DynMat;
};
