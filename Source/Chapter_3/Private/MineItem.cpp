#include "MineItem.h"
#include "MainGameState.h"
#include "MainGameInstance.h"
#include "Components/SphereComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Particles/ParticleSystemComponent.h"

AMineItem::AMineItem() {
	ExplosionDelay = 2.0f;
	ExplosionRadius = 300.0f;
	ExplosionDamage = 30.0f;
	ItemType = "Mine";

	bHasExploded = false;

	ExplosionCollision = CreateDefaultSubobject<USphereComponent>(TEXT("ExplosionCollision"));
	ExplosionCollision->InitSphereRadius(ExplosionRadius);
	ExplosionCollision->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
	ExplosionCollision->SetupAttachment(Scene);
}

void AMineItem::ActivateItem(AActor* Activator) {
	if (bHasExploded) return;
	Super::ActivateItem(Activator);

	if (UGameInstance* GameInstance = GetGameInstance()) {
		UMainGameInstance* MainGameInstance = Cast<UMainGameInstance>(GameInstance);
		if (MainGameInstance) {
			ExplosionDelay -= ((float)(MainGameInstance->CurrentLevel) * 0.5f);
			ExplosionRadius += ((float)(MainGameInstance->CurrentLevel) * 200.0f);
			ExplosionCollision->InitSphereRadius(ExplosionRadius);
		}
	}

	// 게임 월드 -> 타이머 매니저
	// 타이머 핸들러 -> 시간 조정
	GetWorld()->GetTimerManager().SetTimer(ExplosionTimerHandle, this, &AMineItem::Explosion, ExplosionDelay, false);
	bHasExploded = true;
}

void AMineItem::Explosion() {
	UParticleSystemComponent* Particle = nullptr;

	if (ExplosionParticle) {
		Particle = UGameplayStatics::SpawnEmitterAtLocation(GetWorld(), ExplosionParticle, GetActorLocation(), GetActorRotation(), false);
	}
	if (ExplosionSound) {
		UGameplayStatics::SpawnSoundAtLocation(GetWorld(), ExplosionSound, GetActorLocation());
	}

	TArray<AActor*> OverlappingActors;
	ExplosionCollision->GetOverlappingActors(OverlappingActors);

	AMainGameState* MainGameState = GetWorld() ? GetWorld()->GetGameState<AMainGameState>() : nullptr;

	for (AActor* Actor : OverlappingActors) {
		if (Actor && Actor->ActorHasTag("Player")) {
			if (!MainGameState->EndThisWave) {
				// 지뢰 폭발 로직
				UGameplayStatics::ApplyDamage(
					Actor,
					ExplosionDamage,
					nullptr,
					this,
					UDamageType::StaticClass()
				);
			}
		}
	}

	if (Particle) {
		FTimerHandle DestroyParticleTimerHandle;

		GetWorld()->GetTimerManager().SetTimer(
			DestroyParticleTimerHandle,
			[Particle]() {
				Particle->DestroyComponent();
			},
			1.8f,
			false
		);
	}

	DestroyItem();
}