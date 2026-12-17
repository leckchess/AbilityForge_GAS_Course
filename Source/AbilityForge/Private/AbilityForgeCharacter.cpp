// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilityForgeCharacter.h"

#include "AbilitySystemComponent.h"
#include "EnhancedInputComponent.h"
#include "Abilities/Abilities/AbilityForge_GameplayAbilityBase.h"
#include "Abilities/Attributes/AbilityForge_AttributeSet.h"
#include "Components/AbilityForge_ASC.h"
#include "Core/AbilityForgeGameplayTags.h"
#include "Core/AbilityForge_PlayerState.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "UI/AbilityForgeHUDWidget.h"

AAbilityForgeCharacter::AAbilityForgeCharacter()
{
	GetCharacterMovement()->GetNavAgentPropertiesRef().bCanCrouch = true;
	GetCharacterMovement()->SetCrouchedHalfHeight(50.0f);
	GetCharacterMovement()->MaxWalkSpeedCrouched = 100.f;

	HUDWidgetClass = UAbilityForgeHUDWidget::StaticClass();
}

UAbilitySystemComponent* AAbilityForgeCharacter::GetAbilitySystemComponent() const
{
	const AAbilityForge_PlayerState* PS = Cast<AAbilityForge_PlayerState>(GetPlayerState());
	return PS ? PS->GetAbilitySystemComponent() : nullptr;
}

void AAbilityForgeCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);
	InitAbilitySystemComponentInfo();

	if (AAbilityForge_PlayerState* PS = Cast<AAbilityForge_PlayerState>(GetPlayerState()))
	{
		PS->InitDefaultAttributes();
		PS->InitStartupGameEffects();
	}
}

void AAbilityForgeCharacter::NotifyControllerChanged()
{
	Super::NotifyControllerChanged();
	CreateHUD();
}

void AAbilityForgeCharacter::OnRep_PlayerState()
{
	Super::OnRep_PlayerState();
	InitAbilitySystemComponentInfo();
}

void AAbilityForgeCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		if (DashInputAction)
		{
			EnhancedInput->BindAction(DashInputAction, ETriggerEvent::Started, this, &ThisClass::OnDashInput);
			EnhancedInput->BindAction(CrouchInputAction, ETriggerEvent::Started, this, &ThisClass::OnCrouchInputPressed);
			EnhancedInput->BindAction(CrouchInputAction, ETriggerEvent::Completed, this, &ThisClass::OnCrouchInputReleased);
			EnhancedInput->BindAction(CrouchInputAction, ETriggerEvent::Canceled, this, &ThisClass::OnCrouchInputReleased);
			EnhancedInput->BindAction(SprintInputAction, ETriggerEvent::Started, this, &ThisClass::OnSprintInputPressed);
			EnhancedInput->BindAction(SprintInputAction, ETriggerEvent::Completed, this, &ThisClass::OnSprintInputReleased);
			EnhancedInput->BindAction(SprintInputAction, ETriggerEvent::Canceled, this, &ThisClass::OnSprintInputReleased);
		}
	}
}

void AAbilityForgeCharacter::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);

	if (HUDWidget)
	{
		HUDWidget->RemoveFromParent();
		HUDWidget = nullptr;
	}
}

void AAbilityForgeCharacter::InitAbilitySystemComponentInfo()
{
	AAbilityForge_PlayerState* PS = Cast<AAbilityForge_PlayerState>(GetPlayerState());
	UAbilitySystemComponent* ASC = PS ? PS->GetAbilitySystemComponent() : nullptr;

	if (!ASC)
	{
		return;
	}

	ASC->InitAbilityActorInfo(PS,this);
	UE_LOG(LogTemp,Log,TEXT("GAS Init -- Authority = %d Local = %d Owner = %s Avatar = %s"),HasAuthority(), IsLocallyControlled(), *GetNameSafe(ASC->GetOwnerActor()), *GetNameSafe(ASC->GetAvatarActor()));

	if (HasAuthority())
	{
		PS->GrandStartupAbilities();
	}
	
	ASC->GetGameplayAttributeValueChangeDelegate(UAbilityForge_AttributeSet::GetHealthAttribute()).AddUObject(this, &AAbilityForgeCharacter::OnPlayerHealthChange);
}

void AAbilityForgeCharacter::OnPlayerHealthChange(const FOnAttributeChangeData& Data)
{
	UE_LOG(LogTemp,Log,TEXT("Health Changed from %f to %f"), Data.OldValue, Data.NewValue);
}

void AAbilityForgeCharacter::OnDashInput()
{
	if (!GetAbilitySystemComponent())
	{
		return;
	}

	if (UAbilityForge_ASC* AF_ASC = Cast<UAbilityForge_ASC>(GetAbilitySystemComponent()))
	{
		AF_ASC->ActivateAbilityByTag(AbilityForgeTags::Ability_Movement_Dash);
	}
}

void AAbilityForgeCharacter::OnCrouchInputPressed()
{
	if (!GetAbilitySystemComponent())
	{
		return;
	}

	if (UAbilityForge_ASC* AF_ASC = Cast<UAbilityForge_ASC>(GetAbilitySystemComponent()))
	{
		AF_ASC->PressAbilityInput(AbilityForgeTags::Ability_Movement_Crouch);
	}
}

void AAbilityForgeCharacter::OnCrouchInputReleased()
{
	if (!GetAbilitySystemComponent())
	{
		return;
	}

	if (UAbilityForge_ASC* AF_ASC = Cast<UAbilityForge_ASC>(GetAbilitySystemComponent()))
	{
		AF_ASC->ReleaseAbilityInput(AbilityForgeTags::Ability_Movement_Crouch);
	}
}

void AAbilityForgeCharacter::OnSprintInputPressed()
{
	if (!GetAbilitySystemComponent())
	{
		return;
	}

	if (UAbilityForge_ASC* AF_ASC = Cast<UAbilityForge_ASC>(GetAbilitySystemComponent()))
	{
		AF_ASC->PressAbilityInput(AbilityForgeTags::Ability_Movement_Sprint);
	}
}

void AAbilityForgeCharacter::OnSprintInputReleased()
{
	if (!GetAbilitySystemComponent())
	{
		return;
	}

	if (UAbilityForge_ASC* AF_ASC = Cast<UAbilityForge_ASC>(GetAbilitySystemComponent()))
	{
		AF_ASC->ReleaseAbilityInput(AbilityForgeTags::Ability_Movement_Sprint);
	}
}

void AAbilityForgeCharacter::CreateHUD()
{
	if (HUDWidget || !HUDWidgetClass || !IsLocallyControlled())
	{
		return;
	}

	APlayerController* PC = Cast<APlayerController>(GetController());
	if (!PC)
	{
		return;
	}

	HUDWidget = CreateWidget<UAbilityForgeHUDWidget>(PC, HUDWidgetClass);
	if (HUDWidget)
	{
		HUDWidget->AddToViewport();
	}
}