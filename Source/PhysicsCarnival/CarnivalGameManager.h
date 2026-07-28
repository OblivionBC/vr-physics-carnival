#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "CarnivalGameManager.generated.h"

class ACarnivalGameBase;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnTicketsChanged, int32, TotalTickets);

/** Session-wide tally: sums every stall's score into a running ticket total. */
UCLASS()
class PHYSICSCARNIVAL_API ACarnivalGameManager : public AActor
{
	GENERATED_BODY()

public:
	ACarnivalGameManager();

	UFUNCTION(BlueprintPure, Category = "Carnival|Manager")
	int32 GetTotalTickets() const { return TotalTickets; }

	/** Bind a session-summary widget here. */
	UPROPERTY(BlueprintAssignable, Category = "Carnival|Manager")
	FOnTicketsChanged OnTicketsChanged;

	/** Every stall in the session. Assign in the editor. */
	UPROPERTY(EditInstanceOnly, BlueprintReadWrite, Category = "Carnival|Manager")
	TArray<ACarnivalGameBase*> Stalls;

protected:
	virtual void BeginPlay() override;

private:
	// Any stall's score changing recomputes the total from all stalls.
	UFUNCTION()
	void HandleStallScoreChanged(int32 NewScore);

	void Recompute();

	UPROPERTY(VisibleAnywhere, Category = "Carnival|Manager")
	int32 TotalTickets = 0;
};
