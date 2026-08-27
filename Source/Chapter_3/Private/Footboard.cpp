#include "Footboard.h"

AFootboard::AFootboard()
{
	SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
	SetRootComponent(SceneRoot);

	StaticMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMesh"));
	StaticMesh->SetupAttachment(SceneRoot);

	static ConstructorHelpers::FObjectFinder<UStaticMesh> MeshAsset(TEXT("/Game/Resources/Shapes/Shape_Cube.Shape_Cube"));
	if (MeshAsset.Succeeded()) {
		StaticMesh->SetStaticMesh(MeshAsset.Object);
	}

	static ConstructorHelpers::FObjectFinder<UMaterial> MaterialAsset(TEXT("/Game/Resources/Materials/M_CobbleStone_Rough.M_CobbleStone_Rough"));
	if (MaterialAsset.Succeeded()) {
		StaticMesh->SetMaterial(0, MaterialAsset.Object);
	}

	Speed = 1000.0f;
	PrimaryActorTick.bCanEverTick = true;
}

void AFootboard::BeginPlay()
{
	Super::BeginPlay();
	
	SetActorScale3D(FVector(2.0f, 2.0f, 0.5f));
	ResetActorPosition();
}

void AFootboard::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	FVector DeltaLocation = GetActorForwardVector() * Speed * DeltaTime;
	float Distance = (StartLocation - GetActorLocation()).Length();

	if (!FMath::IsNearlyZero(Speed)) {
		if (IsTurn && Distance < MaxRange) {
			IsTurn = false;
		}
		else if (!IsTurn && Distance >= MaxRange) {
			IsTurn = true;
			Speed *= -1.0f;
		}
		AddActorLocalOffset(DeltaLocation);
	}
}

void AFootboard::ResetActorPosition() {
	SetActorLocation(FVector::ZeroVector);
}

