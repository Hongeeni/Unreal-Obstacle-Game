#pragma once

#include "CoreMinimal.h"
#include "ItemSpawnRow.h"
#include "GameFramework/Actor.h"
#include "SpawnVolume.generated.h"

class UBoxComponent;

UCLASS()
class CHAPTER_3_API ASpawnVolume : public AActor
{
	GENERATED_BODY()
	
public:	
	ASpawnVolume();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "SpawnArea")
	USceneComponent* Scene;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "SpawnArea")
	UBoxComponent* SpawnArea;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SpawnArea")
	UDataTable* ItemDataTable;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SpawnArea")
	AActor* FootBoardActor;

	UFUNCTION(BlueprintCallable, Category = "SpawnArea")
	AActor* SpawnRandomItem();

	FItemSpawnRow* GetRandomItem() const;
	AActor* SpawnItem(TSubclassOf<AActor> ItemClass);
	AActor* SpawnFootBoard();
	FVector GetRandomPointInVolume(bool bIsItem) const;
};
