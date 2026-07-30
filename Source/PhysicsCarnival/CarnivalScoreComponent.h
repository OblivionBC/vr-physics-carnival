#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "CarnivalScoreComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnScoreChanged, int32, NewScore);

/** Tracks a stall's points and broadcasts changes for world-space UI to bind to. */
UCLASS(ClassGroup = (Carnival), meta = (BlueprintSpawnableComponent))
class PHYSICSCARNIVAL_API UCarnivalScoreComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UCarnivalScoreComponent();

	UFUNCTION(BlueprintCallable, Category = "Carnival|Score")
	void AddScore(int32 Points);

	UFUNCTION(BlueprintCallable, Category = "Carnival|Score")
	void ResetScore();

	UFUNCTION(BlueprintPure, Category = "Carnival|Score")
	int32 GetScore() const { return Score; }

	/** Best score this session; survives ResetScore. */
	UFUNCTION(BlueprintPure, Category = "Carnival|Score")
	int32 GetHighScore() const { return HighScore; }

	UPROPERTY(BlueprintAssignable, Category = "Carnival|Score")
	FOnScoreChanged OnScoreChanged;

	/** Unique id for persisting this stall's best score across sessions (via USaveGame).
	 *  Leave None to keep the high score in-memory only. */
	UPROPERTY(EditAnywhere, Category = "Carnival|Score")
	FName SaveId;

protected:
	virtual void BeginPlay() override;

private:
	void PersistHighScore();

	UPROPERTY(VisibleAnywhere, Category = "Carnival|Score")
	int32 Score = 0;

	UPROPERTY(VisibleAnywhere, Category = "Carnival|Score")
	int32 HighScore = 0;
};
