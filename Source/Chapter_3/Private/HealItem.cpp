#include "HealItem.h"
#include "MainCharacter.h"

AHealItem::AHealItem() {
	HealAmount = 20.0f;
	ItemType = "Heal";
}

void AHealItem::ActivateItem(AActor* Activator) {
	Super::ActivateItem(Activator);

	if (Activator && Activator->ActorHasTag("Player")) {
		// 플레이어 체력 회복 로직
		if (AMainCharacter* PlayerCharacter = Cast<AMainCharacter>(Activator)) {
			PlayerCharacter->AddHealth(HealAmount);
		}

		DestroyItem();
	}
}