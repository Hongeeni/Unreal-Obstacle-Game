#include "MainCharacter.h"
#include "MainPlayerController.h"
#include "MainGameState.h"
#include "MainGameInstance.h"
#include "EnhancedInputComponent.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/WidgetComponent.h"
#include "Components/TextBlock.h"

AMainCharacter::AMainCharacter()
{
	PrimaryActorTick.bCanEverTick = false;

	SpringArmComp = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
	SpringArmComp->SetupAttachment(RootComponent);
	SpringArmComp->TargetArmLength = 300.0f;
	SpringArmComp->bUsePawnControlRotation = true;

	CameraComp = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	CameraComp->SetupAttachment(SpringArmComp, USpringArmComponent::SocketName);
	CameraComp->bUsePawnControlRotation = false;

	OverheadWidget = CreateDefaultSubobject<UWidgetComponent>(TEXT("OverheadWidget"));
	OverheadWidget->SetupAttachment(GetMesh());
	OverheadWidget->SetWidgetSpace(EWidgetSpace::Screen);

	NormalSpeed = 600.0f;
	SprintSpeedMultiplier = 1.75f;
	SprintSpeed = NormalSpeed * SprintSpeedMultiplier;

	GetCharacterMovement()->MaxWalkSpeed = NormalSpeed;
}

void AMainCharacter::BeginPlay() {
	Super::BeginPlay();

	if (UGameInstance* GameInstance = GetGameInstance()) {
		UMainGameInstance* MainGameInstance = Cast<UMainGameInstance>(GameInstance);
		if (MainGameInstance) {
			CurrentHealth = MainGameInstance->CurrentHealth;
		}
	}

	UpdateOverheadHP();
}

void AMainCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) {
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(PlayerInputComponent)) {
		if (AMainPlayerController* PlayerController = Cast<AMainPlayerController>(GetController())) {
			if (PlayerController->MoveAction) {
				EnhancedInput->BindAction(
					PlayerController->MoveAction,
					ETriggerEvent::Triggered,
					this,
					&AMainCharacter::Move
				);
			}

			if (PlayerController->JumpAction) {
				EnhancedInput->BindAction(
					PlayerController->JumpAction,
					ETriggerEvent::Triggered,
					this,
					&AMainCharacter::StartJump
				);

				EnhancedInput->BindAction(
					PlayerController->JumpAction,
					ETriggerEvent::Completed,
					this,
					&AMainCharacter::EndJump
				);
			}

			if (PlayerController->LookAction) {
				EnhancedInput->BindAction(
					PlayerController->LookAction,
					ETriggerEvent::Triggered,
					this,
					&AMainCharacter::Look
				);
			}

			if (PlayerController->SprintAction) {
				EnhancedInput->BindAction(
					PlayerController->SprintAction,
					ETriggerEvent::Triggered,
					this,
					&AMainCharacter::StartSprint
				);

				EnhancedInput->BindAction(
					PlayerController->SprintAction,
					ETriggerEvent::Completed,
					this,
					&AMainCharacter::EndSprint
				);
			}
		}
	}
}

void AMainCharacter::Move(const FInputActionValue& value) {
	if (!Controller) return;

	const FVector2D MoveInput = value.Get<FVector2D>();

	if (!FMath::IsNearlyZero(MoveInput.X)) {
		AddMovementInput(GetActorForwardVector(), MoveInput.X);
	}
	if (!FMath::IsNearlyZero(MoveInput.Y)) {
		AddMovementInput(GetActorRightVector(), MoveInput.Y);
	}
}
void AMainCharacter::StartJump(const FInputActionValue& value) {
	if (value.Get<bool>()) {
		Jump();
	}
}
void AMainCharacter::EndJump(const FInputActionValue& value) {
	if (!value.Get<bool>()) {
		StopJumping();
	}
}
void AMainCharacter::Look(const FInputActionValue& value) {
	const FVector2D LookInput = value.Get<FVector2D>();

	// Yaw: 도리도리
	AddControllerYawInput(LookInput.X);
	// Pitch: 끄덕끄덕
	AddControllerPitchInput(LookInput.Y);
}
void AMainCharacter::StartSprint(const FInputActionValue& value) {
	if (GetCharacterMovement()) {
		GetCharacterMovement()->MaxWalkSpeed = SprintSpeed;
	}
}
void AMainCharacter::EndSprint(const FInputActionValue& value) {
	if (GetCharacterMovement()) {
		GetCharacterMovement()->MaxWalkSpeed = NormalSpeed;
	}
}

float AMainCharacter::GetHealth() const {
	return CurrentHealth;
}

void AMainCharacter::AddHealth(float HealAmount) {
	CurrentHealth = FMath::Clamp(CurrentHealth + HealAmount, 0.0f, MaxHealth);
	UpdateOverheadHP();
}

float AMainCharacter::TakeDamage(
	float DamageAmount,
	struct FDamageEvent const& DamageEvent,
	AController* EventInstigator,
	AActor* DamageCauser) {
	float ActualDamage = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);

	CurrentHealth = FMath::Clamp(CurrentHealth - DamageAmount, 0.0f, MaxHealth);
	UpdateOverheadHP();

	if (CurrentHealth <= 0.0f) {
		OnDeath();
	}

	return ActualDamage;
}

void AMainCharacter::OnDeath() {
	// 플레이어 사망 로직
	AMainGameState* MainGameState = GetWorld() ? GetWorld()->GetGameState<AMainGameState>() : nullptr;

	if (APlayerController* PlayerController = GetWorld()->GetFirstPlayerController()) {
		if (AMainPlayerController* MainPlayerController = Cast<AMainPlayerController>(PlayerController)) {
			MainPlayerController->RemoveIMC();
			MainPlayerController->FadeOutScreen();
		}
	}

	if (MainGameState) {
		FTimerHandle FadeOutTimerHandle;
		GetWorldTimerManager().SetTimer(FadeOutTimerHandle, MainGameState, &AMainGameState::OnGameOver, 4.0f, false);
	}
}

void AMainCharacter::UpdateOverheadHP() {
	if (!OverheadWidget) return;

	UUserWidget* OverheadWidgetInstance = OverheadWidget->GetUserWidgetObject();
	if (!OverheadWidgetInstance) return;

	if (UTextBlock* HPText = Cast<UTextBlock>(OverheadWidgetInstance->GetWidgetFromName(TEXT("CharacterHP")))) {
		HPText->SetText(FText::FromString(FString::Printf(TEXT("%.0f / %.0f"), CurrentHealth, MaxHealth)));
	}

	if (UGameInstance* GameInstance = GetGameInstance()) {
		UMainGameInstance* MainGameInstance = Cast<UMainGameInstance>(GameInstance);
		if (MainGameInstance) {
			MainGameInstance->CurrentHealth = CurrentHealth;
		}
	}
}