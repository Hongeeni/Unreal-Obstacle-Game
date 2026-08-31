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

	PrimaryActorTick.bCanEverTick = true;
}

void AFootboard::BeginPlay()
{
	Super::BeginPlay();

	MaxRange = FMath::FRandRange(500.0f, 1000.0f);
	Speed = FMath::FRandRange(200.0f, 1000.0f);

	MoveForward = FMath::RandBool();
	if (MoveForward) {
		MoveRight = FMath::RandBool();
		if (MoveRight) {
			IsReverse = FMath::RandBool();
		}
	}

	StartLocation = GetActorLocation();
	MaxLocation = StartLocation;
	MinLocation = StartLocation;

	if (MoveForward) {
		MaxLocation.X += MaxRange;
		MinLocation.X -= MaxRange;

		if (MoveRight) {
			if (IsReverse) {
				MaxLocation.Y -= MaxRange;
				MinLocation.Y += MaxRange;
			}
			else {
				MaxLocation.Y += MaxRange;
				MinLocation.Y -= MaxRange;
			}
		}
	}
	else {
		if (MoveRight) {
			MaxLocation.Y += MaxRange;
			MinLocation.Y -= MaxRange;
		}
		else {
			Speed = 0.0f;
			PrimaryActorTick.bCanEverTick = false;
		}
	}
}

void AFootboard::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	float Distance = FVector::Dist(GetActorLocation(), StartLocation);

	if (!FMath::IsNearlyZero(Speed)) {
		if (IsTurn && Distance < MaxRange) {
			IsTurn = false;
		}
		else if (!IsTurn && Distance >= MaxRange) {
			IsTurn = true;
			Speed *= -1.0f;
		}

		if (MoveForward && MoveRight) {
			if (!IsReverse) {
				DeltaLocation = (GetActorForwardVector() + GetActorRightVector()) * Speed * DeltaTime;
			}
			else {
				DeltaLocation = (GetActorForwardVector() - GetActorRightVector()) * Speed * DeltaTime;
			}
		}
		else {
			if (MoveForward) {
				DeltaLocation = GetActorForwardVector() * Speed * DeltaTime;
			}
			else {
				DeltaLocation = GetActorRightVector() * Speed * DeltaTime;
			}
		}
		AddActorLocalOffset(DeltaLocation);
	}
}

