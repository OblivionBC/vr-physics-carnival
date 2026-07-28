#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ProjectileRack.generated.h"

class AGrabbableProp;

/** Spawns throwable props at fixed local transforms and refills consumed ones. */
UCLASS()
class PHYSICSCARNIVAL_API AProjectileRack : public AActor
{
	GENERATED_BODY()

public:
	AProjectileRack();

	/** Respawn any slot whose prop was destroyed or thrown away. */
	UFUNCTION(BlueprintCallable, Category = "Carnival|Rack")
	void Refill();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Carnival|Rack")
	TSubclassOf<AGrabbableProp> PropClass;

	/** One spawn point per throwable, relative to the rack. Add these in the editor. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Carnival|Rack")
	TArray<FTransform> SpawnTransforms;

protected:
	virtual void BeginPlay() override;

private:
	// One entry per SpawnTransforms slot; may be null after a prop is destroyed.
	UPROPERTY(Transient)
	TArray<AGrabbableProp*> Spawned;
};
