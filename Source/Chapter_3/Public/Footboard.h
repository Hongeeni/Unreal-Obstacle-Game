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

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item/Properties")
	FVector StartLocation = FVector::ZeroVector;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item/Properties")
	float MaxRange = 2500.0f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item/Properties")
	float Speed = 0.0f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item/Properties")
	bool IsTurn = false;

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

	UFUNCTION(BlueprintCallable, Category = "Item/Actions")
	void ResetActorPosition();
};
