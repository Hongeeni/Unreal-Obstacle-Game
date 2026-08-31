#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Footboard.generated.h"

UCLASS()
class CHAPTER_3_API AFootboard : public AActor
{
	GENERATED_BODY()
	
public:	
	AFootboard();

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Item/Components")
	USceneComponent* SceneRoot;
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Item/Components")
	UStaticMeshComponent* StaticMesh;

	FVector DeltaLocation = FVector::ZeroVector;
	FVector StartLocation = FVector::ZeroVector;
	FVector MaxLocation = FVector::ZeroVector;
	FVector MinLocation = FVector::ZeroVector;
	bool MoveForward = true;
	bool MoveRight = true;
	bool IsReverse = false;

	float MaxRange = 2500.0f;
	float Speed = 0.0f;

	bool IsTurn = false;

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
};
