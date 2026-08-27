#include "Item.h"

//DEFINE_LOG_CATEGORY(MyLog);

// 생성자 : 메모리에 생김. 한 번만 호출.
AItem::AItem()
{
	SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
	SetRootComponent(SceneRoot);

	StaticMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMesh"));
	StaticMesh->SetupAttachment(SceneRoot);

	static ConstructorHelpers::FObjectFinder<UStaticMesh> MeshAsset(TEXT("/Game/Resources/Props/SM_Potion_A.SM_Potion_A"));
	if (MeshAsset.Succeeded()) {
		StaticMesh->SetStaticMesh(MeshAsset.Object);
	}

	static ConstructorHelpers::FObjectFinder<UMaterial> MaterialAsset(TEXT("/Game/Resources/Materials/M_Metal_Burnished_Steel.M_Metal_Burnished_Steel"));
	if (MaterialAsset.Succeeded()) {
		StaticMesh->SetMaterial(0, MaterialAsset.Object);
	}

	//UE_LOG(MyLog, Warning, TEXT("%s"), *GetName());

	RotationSpeed = 45.0f;
	PrimaryActorTick.bCanEverTick = true;
}

//PostInitializeComponents() : 컴포넌트가 완성된 직후 호출. 컴포넌트끼리 데이터를 주고 받거나 상호작용.
/*
void AItem::PostInitializeComponents() {
	Super::PostInitializeComponents();
}
*/

//BeginPlay() : 배치(Spawn) 직후 호출.
void AItem::BeginPlay() {
	Super::BeginPlay();

	// 로그 출력
	//UE_LOG(LogTemp, Warning, TEXT("My Log!"));
	//UE_LOG(MyLog, Warning, TEXT("My Log!"));
	//UE_LOG(MyLog, Warning, TEXT("%s BeginPlay"), *GetName());

	// 액터의 위치
	//SetActorLocation(FVector(200.0f, 200.0f, 100.0f));
	// 액터의 회전 -> FRotator(Pitch, Yaw, Roll)
	//SetActorRotation(FRotator(0.0f, 90.0f, 0.0f));
	// 액터의 크기
	//SetActorScale3D(FVector(2.0f));
	//SetActorScale3D(FVector(2.0f, 2.0f, 2.0f));

	// 액터의 위치, 회전, 크기를 한 번에 설정
	FVector newLocation(100.0f, -100.0f, 200.0f);
	FRotator newRotation((0.0f, 90.0f, 0.0f));
	FVector newScale(1.0f, 1.0f, 1.0f);

	FTransform newTransform(newRotation, newLocation, newScale);

	// Transform 전체를 핸들링 하는 함수,
	SetActorTransform(newTransform);

	// Blueprint에서 해당 이벤트 노드의 내용을 가져옴.
	//OnItemPickedUp();
}

//Tick(float DeltaTime) : 매 프레임마다 호출. DeltaTime은 지난 프레임과 현재 프레임 사이의 시간 간격.
void AItem::Tick(float DeltaTime) {
	Super::Tick(DeltaTime);

	if (!FMath::IsNearlyZero(RotationSpeed)) {
		AddActorLocalRotation(FRotator(RotationSpeed * DeltaTime, RotationSpeed * DeltaTime, RotationSpeed * DeltaTime));
	}
}

//Destoyed() : 메모리에서 삭제되기 직전에 호출.
/*
void AItem::Destroyed() {
	UE_LOG(MyLog, Warning, TEXT("%s Destroyed"), *GetName());
	Super::Destroyed();
}
*/

//EndPlay() : 게임 종료, 레벨 전환, 액터 삭제(Destoyed()) 등의 상황에 호출됨. 직접 호출하지 않으면 자동으로 호출.
/*
void AItem::EndPlay(const EEndPlayReason::Type EndPlayReason) {
	UE_LOG(MyLog, Warning, TEXT("%s EndPlay"), *GetName());

	Super::EndPlay(EndPlayReason);
}
*/

void AItem::ResetActorPosition() {
	SetActorLocation(FVector::ZeroVector);
}

float AItem::GetRotationSpeed() const {
	return RotationSpeed;
}