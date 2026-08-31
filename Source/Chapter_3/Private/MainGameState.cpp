#include "MainGameState.h"
#include "MainGameInstance.h"
#include "MainPlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "SpawnVolume.h"
#include "CoinItem.h"
#include "Components/TextBlock.h"
#include "Blueprint/UserWidget.h"

#include <cmath>

AMainGameState::AMainGameState() {
	EndThisWave = false;
	Score = 0;
	SpawnedCoinCount = 0;
	CollectedCoinCount = 0;
	WaveDuration = 65.0f;
	CurrentLevel = 0;
	MaxLevel = 2;
	CurrentWave = 0;
	MaxWave = 2;
}

void AMainGameState::BeginPlay() {
	Super::BeginPlay();

	StartLevel();

	GetWorldTimerManager().SetTimer(HUDUpdateTimerHandle, this, &AMainGameState::UpdateHUD, 0.1f, true);
}

int32 AMainGameState::GetScore() const {
	return Score;
}

void AMainGameState::AddScore(int32 Amount) {
	if (UGameInstance* GameInstance = GetGameInstance()) {
		UMainGameInstance* MainGameInstance = Cast<UMainGameInstance>(GameInstance);
		if (MainGameInstance) {
			MainGameInstance->AddToTotalScore(Amount);
		}
	}
}

void AMainGameState::StartLevel() {
	if (APlayerController* PlayerController = GetWorld()->GetFirstPlayerController()) {
		if (AMainPlayerController* MainPlayerController = Cast<AMainPlayerController>(PlayerController)) {
			MainPlayerController->ShowGameHUD();
			MainPlayerController->FadeInScreen();
			GetWorldTimerManager().SetTimer(FadeTimerHandle, MainPlayerController, &AMainPlayerController::InsertIMC, 4.0f, false);
		}
	}

	if (UGameInstance* GameInstance = GetGameInstance()) {
		UMainGameInstance* MainGameInstance = Cast<UMainGameInstance>(GameInstance);
		if (MainGameInstance) {
			CurrentLevel = MainGameInstance->CurrentLevel;
			CurrentWave = MainGameInstance->CurrentWave;
		}
	}

	SpawnedCoinCount = 0;
	CollectedCoinCount = 0;

	TArray<AActor*> FoundVolumes;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), ASpawnVolume::StaticClass(), FoundVolumes);

	const int32 ItemToSpawn = (pow(2, CurrentLevel) * 40) + (CurrentLevel * 20) + (CurrentWave * 20);
	const int32 FootBoardToSpawn = 3 * (CurrentLevel + 2);

	if (FoundVolumes.Num() > 0)
	{
		ASpawnVolume* SpawnVolume = Cast<ASpawnVolume>(FoundVolumes[0]);
		if (SpawnVolume)
		{
			for (int32 i = 0; i < ItemToSpawn; i++)
			{
				AActor* SpawnedActor = SpawnVolume->SpawnRandomItem();
				if (SpawnedActor && SpawnedActor->IsA(ACoinItem::StaticClass()))
				{
					SpawnedCoinCount++;
				}
			}

			for (int32 i = 0; i < FootBoardToSpawn; i++) {
				AActor* SpawnedActor = SpawnVolume->SpawnFootBoard();
			}
		}
	}

	GetWorldTimerManager().SetTimer(WaveTimerHandle, this, &AMainGameState::OnWaveTimeUp, (WaveDuration - (15.0f * CurrentWave)), false);
}

void AMainGameState::OnWaveTimeUp() {
	NextWave();
}

void AMainGameState::OnCoinCollected() {
	CollectedCoinCount++;

	if (SpawnedCoinCount > 0 && CollectedCoinCount >= SpawnedCoinCount) {
		NextWave();
	}
}

void AMainGameState::GoToNext() {
	UGameplayStatics::OpenLevel(GetWorld(), LevelMapNames[CurrentLevel]);
}

void AMainGameState::EndLevel() {
	CurrentLevel++;

	if (UGameInstance* GameInstance = GetGameInstance()) {
		UMainGameInstance* MainGameInstance = Cast<UMainGameInstance>(GameInstance);
		if (MainGameInstance) {
			AddScore(Score);

			MainGameInstance->CurrentLevel = CurrentLevel;
			MainGameInstance->CurrentWave = 0;

			MainGameInstance->CurrentHealth = 100.0f;
		}
	}

	if (CurrentLevel > MaxLevel) {
		if (APlayerController* PlayerController = GetWorld()->GetFirstPlayerController()) {
			if (AMainPlayerController* MainPlayerController = Cast<AMainPlayerController>(PlayerController)) {
				MainPlayerController->RemoveIMC();
				MainPlayerController->FadeOutScreen();
			}
		}

		GetWorldTimerManager().SetTimer(FadeTimerHandle, this, &AMainGameState::OnGameOver, 4.0f, false);
		return;
	}

	if (LevelMapNames.IsValidIndex(CurrentLevel)) {
		if (APlayerController* PlayerController = GetWorld()->GetFirstPlayerController()) {
			if (AMainPlayerController* MainPlayerController = Cast<AMainPlayerController>(PlayerController)) {
				MainPlayerController->RemoveIMC();
				MainPlayerController->FadeOutScreen();
			}
		}

		GetWorldTimerManager().SetTimer(FadeTimerHandle, this, &AMainGameState::GoToNext, 4.0f, false);
	}
	else {
		if (APlayerController* PlayerController = GetWorld()->GetFirstPlayerController()) {
			if (AMainPlayerController* MainPlayerController = Cast<AMainPlayerController>(PlayerController)) {
				MainPlayerController->RemoveIMC();
				MainPlayerController->FadeOutScreen();
			}
		}

		GetWorldTimerManager().SetTimer(FadeTimerHandle, this, &AMainGameState::OnGameOver, 4.0f, false);
	}
}

void AMainGameState::NextWave() {
	GetWorldTimerManager().ClearTimer(WaveTimerHandle);
	GetWorldTimerManager().ClearTimer(HUDUpdateTimerHandle);
	EndThisWave = true;
	CurrentWave++;

	if (UGameInstance* GameInstance = GetGameInstance()) {
		UMainGameInstance* MainGameInstance = Cast<UMainGameInstance>(GameInstance);
		if (MainGameInstance) {
			AddScore(Score);

			MainGameInstance->CurrentWave = CurrentWave;
		}
	}

	if (CurrentWave > MaxWave) {
		EndLevel();
		return;
	}

	if (LevelMapNames.IsValidIndex(CurrentLevel)) {
		if (APlayerController* PlayerController = GetWorld()->GetFirstPlayerController()) {
			if (AMainPlayerController* MainPlayerController = Cast<AMainPlayerController>(PlayerController)) {
				MainPlayerController->RemoveIMC();
				MainPlayerController->FadeOutScreen();
			}
		}

		GetWorldTimerManager().SetTimer(FadeTimerHandle, this, &AMainGameState::GoToNext, 4.0f, false);
	}
	else {
		if (APlayerController* PlayerController = GetWorld()->GetFirstPlayerController()) {
			if (AMainPlayerController* MainPlayerController = Cast<AMainPlayerController>(PlayerController)) {
				MainPlayerController->RemoveIMC();
				MainPlayerController->FadeOutScreen();
			}
		}

		GetWorldTimerManager().SetTimer(FadeTimerHandle, this, &AMainGameState::OnGameOver, 4.0f, false);
		return;
	}
}

void AMainGameState::OnGameOver() {
	// 게임 종료 로직
	if (APlayerController* PlayerController = GetWorld()->GetFirstPlayerController()) {
		if (AMainPlayerController* MainPlayerController = Cast<AMainPlayerController>(PlayerController)) {
			MainPlayerController->SetPause(true);
			MainPlayerController->ShowMainMenu(true);
		}
	}
}

void AMainGameState::UpdateHUD() {
	if (APlayerController* PlayerController = GetWorld()->GetFirstPlayerController()) {
		if (AMainPlayerController* MainPlayerController = Cast<AMainPlayerController>(PlayerController)) {
			if (UUserWidget* HUDWidget = MainPlayerController->GetHUDWidget()) {
				if (UTextBlock* TimeText = Cast<UTextBlock>(HUDWidget->GetWidgetFromName(TEXT("TimeValue")))) {
					float RemainingTime = GetWorldTimerManager().GetTimerRemaining(WaveTimerHandle);
					TimeText->SetText(FText::FromString(FString::Printf(TEXT("Time: %.1f"), RemainingTime)));
				}
				if (UTextBlock* ScoreText = Cast<UTextBlock>(HUDWidget->GetWidgetFromName(TEXT("ScoreValue")))) {
					if (UGameInstance* GameInstance = GetGameInstance()) {
						UMainGameInstance* MainGameInstance = Cast<UMainGameInstance>(GameInstance);
						if (MainGameInstance) {
							ScoreText->SetText(FText::FromString(FString::Printf(TEXT("Score: %d"), MainGameInstance->TotalScore)));
						}
					}
				}

				if (UTextBlock* LevelText = Cast<UTextBlock>(HUDWidget->GetWidgetFromName(TEXT("CurrentLevel")))) {
					LevelText->SetText(FText::FromString(FString::Printf(TEXT("Level %d"), CurrentLevel + 1)));
				}
				if (UTextBlock* LevelText = Cast<UTextBlock>(HUDWidget->GetWidgetFromName(TEXT("CurrentWave")))) {
					LevelText->SetText(FText::FromString(FString::Printf(TEXT("Wave %d"), CurrentWave + 1)));
				}
			}
		}
	}
}