#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "InputCoreTypes.h" // EControllerHand
#include "GraspInteractionComponent.generated.h"

class UMotionControllerComponent;
class UPrimitiveComponent;
class APlayerController;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnGrabbed);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnReleased);

/**
 * Bridges the VR template's grab to a physics prop, plus haptics.
 * The owning actor's root must be a UPrimitiveComponent that simulates physics.
 * Blueprint/Enhanced Input calls TryGrab / Release; this class does the rest.
 */
UCLASS(ClassGroup = (Carnival), meta = (BlueprintSpawnableComponent))
class PHYSICSCARNIVAL_API UGraspInteractionComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UGraspInteractionComponent();

	/** Attach owner to the controller and stop physics sim so it tracks the hand. */
	UFUNCTION(BlueprintCallable, Category = "Carnival|Grasp")
	bool TryGrab(UMotionControllerComponent* Controller);

	/** Detach, re-enable physics, and fling the prop with the controller's velocity. */
	UFUNCTION(BlueprintCallable, Category = "Carnival|Grasp")
	void Release(FVector ControllerVelocity, FVector AngularVelocity);

	/** One haptic pulse on the hand that's holding this (grab / impact feedback). */
	UFUNCTION(BlueprintCallable, Category = "Carnival|Grasp")
	void TriggerHaptic(float Intensity, float Duration);

	UFUNCTION(BlueprintPure, Category = "Carnival|Grasp")
	bool IsHeld() const { return HeldController != nullptr; }

	UPROPERTY(BlueprintAssignable, Category = "Carnival|Grasp")
	FOnGrabbed OnGrabbed;

	UPROPERTY(BlueprintAssignable, Category = "Carnival|Grasp")
	FOnReleased OnReleased;

	// Throw feel — tune these by hand in the editor. ponytail: hardware/feel knob, must stay editable.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Carnival|Throw")
	float ThrowLinearMultiplier = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Carnival|Throw")
	float ThrowAngularMultiplier = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Carnival|Grasp")
	float HapticFrequency = 0.6f;

private:
	UPrimitiveComponent* GetPhysicsRoot() const;
	void StopHaptic();

	UPROPERTY(Transient)
	UMotionControllerComponent* HeldController = nullptr;

	UPROPERTY(Transient)
	APlayerController* CachedPC = nullptr;

	EControllerHand HeldHand = EControllerHand::AnyHand;
	FTimerHandle HapticTimer;
};
