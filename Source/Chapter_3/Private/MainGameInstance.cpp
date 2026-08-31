#include "MainGameInstance.h"

UMainGameInstance::UMainGameInstance() {
	TotalScore = 0;
	CurrentLevel = 0;
	CurrentWave = 0;

	CurrentHealth = 100.0f;
}

void UMainGameInstance::AddToTotalScore(int32 Amount) {
	TotalScore += Amount;
}