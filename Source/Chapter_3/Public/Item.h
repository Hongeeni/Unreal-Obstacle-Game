#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Item.generated.h"

// 로그 구현
//DECLARE_LOG_CATEGORY_EXTERN(MyLog, Warning, All);

UCLASS()
class CHAPTER_3_API AItem : public AActor
{
	GENERATED_BODY()
	
public:	
	AItem();

protected:
	// UPROPERTY() -> Unreal Engine의 에디터에서 해당 변수를 노출시키기 위한 매크로
	// Root Component -> 가장 기본이 되는 컴포넌트
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Item/Components")
	USceneComponent* SceneRoot;

	// Static Mesh Component -> 정적 메쉬 컴포넌트
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Item/Components")
	UStaticMeshComponent* StaticMesh;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item/Properties")
	float RotationSpeed = 0.0f;

	//virtual void PostInitializeComponents() override;
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	//virtual void Destroyed() override;
	//virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	// UFUNCTION() -> Unreal Engine의 에디터에서 해당 함수를 노출시키기 위한 매크로
	UFUNCTION(BlueprintCallable, Category = "Item/Actions")
	void ResetActorPosition();

	UFUNCTION(BlueprintPure, Category = "Item/Properties")
	float GetRotationSpeed() const;

	/*
	UFUNCTION(BlueprintImplementableEvent, Category = "Item/Event")
	void OnItemPickedUp();
	*/
};