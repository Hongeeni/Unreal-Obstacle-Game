#pragma once

#include "CoreMinimal.h"
#include "ItemSpawnRow.generated.h"

USTRUCT(BlueprintType)
struct FItemSpawnRow : public FTableRowBase
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FName ItemName;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf<AActor> ItemClass;
	// 하드 레퍼런스 <-> 소프트 레퍼런스

	// 하드 레퍼런스는 항상 메모리에 로드된 상태에서 접근.
	// 소프트 레퍼런스는 클래스 경로만 가지고 있다가 사용할 때 불러옴.

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float SpawnChance;
};
