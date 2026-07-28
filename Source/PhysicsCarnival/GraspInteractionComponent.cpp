#include "GraspInteractionComponent.h"
#include "MotionControllerComponent.h"
#include "Components/PrimitiveComponent.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerController.h"
#include "TimerManager.h"

UGraspInteractionComponent::UGraspInteractionComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

UPrimitiveComponent* UGraspInteractionComponent::GetPhysicsRoot() const
{
	const AActor* Owner = GetOwner();
	return Owner ? Cast<UPrimitiveComponent>(Owner->GetRootComponent()) : nullptr;
}

bool UGraspInteractionComponent::TryGrab(UMotionControllerComponent* Controller)
{
	AActor* Owner = GetOwner();
	UPrimitiveComponent* Root = GetPhysicsRoot();
	if (!Controller || !Owner || !Root)
	{
		return false;
	}

	// Stop simulating so the prop rigidly tracks the hand, then attach.
	Root->SetSimulatePhysics(false);
	Owner->AttachToComponent(Controller, FAttachmentTransformRules::KeepWorldTransform);

	HeldController = Controller;

	// Cache the hand + owning player controller for haptics.
	HeldHand = (Controller->MotionSource == FName("Left")) ? EControllerHand::Left
		: (Controller->MotionSource == FName("Right")) ? EControllerHand::Right
		: EControllerHand::AnyHand;
	if (APawn* Pawn = Cast<APawn>(Controller->GetOwner()))
	{
		CachedPC = Cast<APlayerController>(Pawn->GetController());
	}

	TriggerHaptic(1.0f, 0.05f);
	OnGrabbed.Broadcast();
	return true;
}

void UGraspInteractionComponent::Release(FVector ControllerVelocity, FVector AngularVelocity)
{
	AActor* Owner = GetOwner();
	UPrimitiveComponent* Root = GetPhysicsRoot();
	if (!Owner || !Root)
	{
		return;
	}

	Owner->DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);
	Root->SetSimulatePhysics(true);
	// Transfer the hand's motion so the throw feels real (this is the whole trick).
	Root->SetPhysicsLinearVelocity(ControllerVelocity * ThrowLinearMultiplier);
	Root->SetPhysicsAngularVelocityInDegrees(AngularVelocity * ThrowAngularMultiplier);

	HeldController = nullptr;
	OnReleased.Broadcast();
}

void UGraspInteractionComponent::TriggerHaptic(float Intensity, float Duration)
{
	if (!CachedPC || HeldHand == EControllerHand::AnyHand)
	{
		return;
	}
	CachedPC->SetHapticsByValue(HapticFrequency, FMath::Clamp(Intensity, 0.f, 1.f), HeldHand);

	if (Duration > 0.f && GetWorld())
	{
		GetWorld()->GetTimerManager().SetTimer(HapticTimer, this, &UGraspInteractionComponent::StopHaptic, Duration, false);
	}
}

void UGraspInteractionComponent::StopHaptic()
{
	if (CachedPC && HeldHand != EControllerHand::AnyHand)
	{
		CachedPC->SetHapticsByValue(0.f, 0.f, HeldHand);
	}
}
