#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GrabbableProp.generated.h"

class UStaticMeshComponent;

/**
 * A physics-enabled throwable (ring, ball, beanbag). Score zones filter by PropTag.
 */
UCLASS()
class PHYSICSCARNIVAL_API AGrabbableProp : public AActor
{
	GENERATED_BODY()

public:
	AGrabbableProp();

	/** Return to spawn transform and zero out velocity. */
	UFUNCTION(BlueprintCallable, Category = "Carnival|Prop")
	void ResetToSpawn();

	/** Score zones check this against their RequiredPropTag (e.g. "Ring", "Ball"). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Carnival|Prop")
	FName PropTag;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Carnival|Prop")
	UStaticMeshComponent* Mesh;

protected:
	virtual void BeginPlay() override;

private:
	FTransform SpawnTransform;
};
