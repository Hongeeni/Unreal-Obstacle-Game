#include "MainPlayerController.h"
#include "MainGameState.h"
#include "MainGameInstance.h"
#include "EnhancedInputSubsystems.h"
#include "Blueprint/UserWidget.h"
#include "Kismet/GameplayStatics.h"
#include "Components/TextBlock.h"

AMainPlayerController::AMainPlayerController() : 
	InputMappingContext(nullptr),
	MoveAction(nullptr),
	JumpAction(nullptr),
	LookAction(nullptr),
	SprintAction(nullptr),
	HUDWidgetClass(nullptr),
	HUDWidgetInstance(nullptr),
	MainMenuWidgetClass(nullptr),
	MainMenuWidgetInstance(nullptr)
{
	IsQuit = false;
}

void AMainPlayerController::BeginPlay() {
	Super::BeginPlay();

	FString CurrentMapName = GetWorld()->GetMapName();
	if (CurrentMapName.Contains("MainLevel")) {
		ShowMainMenu(false);
	}
}

UUserWidget* AMainPlayerController::GetHUDWidget() const {
	return HUDWidgetInstance;
}
void AMainPlayerController::ShowGameHUD() {
	if (HUDWidgetInstance) {
		HUDWidgetInstance->RemoveFromParent();
		HUDWidgetInstance = nullptr;
	}

	if (MainMenuWidgetInstance) {
		MainMenuWidgetInstance->RemoveFromParent();
		MainMenuWidgetInstance = nullptr;
	}

	if (HUDWidgetClass) {
		HUDWidgetInstance = CreateWidget<UUserWidget>(this, HUDWidgetClass);
		if (HUDWidgetInstance) {
			HUDWidgetInstance->AddToViewport();

			bShowMouseCursor = false;
			SetInputMode(FInputModeGameOnly());
		}

		AMainGameState* MainGameState = GetWorld() ? GetWorld()->GetGameState<AMainGameState>() : nullptr;
		if (MainGameState) {
			MainGameState->UpdateHUD();
		}
	}
}

void AMainPlayerController::ShowMainMenu(bool bIsRestart) {
	IsQuit = !bIsRestart;

	if (HUDWidgetInstance) {
		HUDWidgetInstance->RemoveFromParent();
		HUDWidgetInstance = nullptr;
	}
	if (MainMenuWidgetInstance) {
		MainMenuWidgetInstance->RemoveFromParent();
		MainMenuWidgetInstance = nullptr;
	}

	if (MainMenuWidgetClass) {
		MainMenuWidgetInstance = CreateWidget<UUserWidget>(this, MainMenuWidgetClass);
		if (MainMenuWidgetInstance) {
			MainMenuWidgetInstance->AddToViewport();

			bShowMouseCursor = true;
			SetInputMode(FInputModeUIOnly());
		}

		if (UTextBlock* ButtonText = Cast<UTextBlock>(MainMenuWidgetInstance->GetWidgetFromName(TEXT("StartButtonText")))) {
			if (bIsRestart) {
				ButtonText->SetText(FText::FromString(TEXT("GameRestart")));
			}
			else {
				ButtonText->SetText(FText::FromString(TEXT("GameStart")));
			}
		}

		if (UTextBlock* ButtonText = Cast<UTextBlock>(MainMenuWidgetInstance->GetWidgetFromName(TEXT("QuitButtonText")))) {
			if (bIsRestart) {
				ButtonText->SetText(FText::FromString(TEXT("MainMenu")));
			}
			else {
				ButtonText->SetText(FText::FromString(TEXT("QuitGame")));
			}
		}

		if (bIsRestart) {
			UFunction* PlayerAnimationFunction = MainMenuWidgetInstance->FindFunction(FName("PlayGameOverAnimation"));
			if (PlayerAnimationFunction) {
				MainMenuWidgetInstance->ProcessEvent(PlayerAnimationFunction, nullptr);
			}

			if (UTextBlock* TotalScoreText = Cast<UTextBlock>(MainMenuWidgetInstance->GetWidgetFromName("TotalScoreText"))) {
				if (UMainGameInstance* MainGameInstance = Cast<UMainGameInstance>(UGameplayStatics::GetGameInstance(this))) {
					TotalScoreText->SetText(FText::FromString(FString::Printf(TEXT("Total Score: %d"), MainGameInstance->TotalScore)));
				}
			}
		}
	}
}

void AMainPlayerController::StartGame() {
	if (UMainGameInstance* MainGameInstance = Cast<UMainGameInstance>(UGameplayStatics::GetGameInstance(this))) {
		MainGameInstance->CurrentLevel = 0;
		MainGameInstance->TotalScore = 0;
	}

	UGameplayStatics::OpenLevel(GetWorld(), FName("FirstLevel"));
	SetPause(false);
}

void AMainPlayerController::QuitGame(bool bIsQuit) {
	if (bIsQuit) {
		// 게임 종료 로직
		UKismetSystemLibrary::QuitGame(GetWorld(), nullptr, EQuitPreference::Quit, false);
	}
	else {
		UGameplayStatics::OpenLevel(GetWorld(), FName("MainLevel"));
		SetPause(false);
	}
}

void AMainPlayerController::InsertIMC() {
	if (ULocalPlayer* LocalPlayer = GetLocalPlayer()) {
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>()) {
			if (InputMappingContext) {
				Subsystem->AddMappingContext(InputMappingContext, 0);
			}
		}
	}
}
void AMainPlayerController::RemoveIMC() {
	if (ULocalPlayer* LocalPlayer = GetLocalPlayer()) {
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>()) {
			if (InputMappingContext) {
				Subsystem->RemoveMappingContext(InputMappingContext);
			}
		}
	}
}

void AMainPlayerController::FadeOutScreen() {
	UFunction* PlayerAnimationFunction = HUDWidgetInstance->FindFunction(FName("PlayFadeOutAnimation"));
	if (PlayerAnimationFunction) {
		HUDWidgetInstance->ProcessEvent(PlayerAnimationFunction, nullptr);
	}
}
void AMainPlayerController::FadeInScreen() {
	UFunction* PlayerAnimationFunction = HUDWidgetInstance->FindFunction(FName("PlayFadeInAnimation"));
	if (PlayerAnimationFunction) {
		HUDWidgetInstance->ProcessEvent(PlayerAnimationFunction, nullptr);
	}
}