// Fill out your copyright notice in the Description page of Project Settings.


#include "Abilities/Abilities/AbilityForge_Sprint.h"

#include "AbilitySystemComponent.h"
#include "Abilities/Attributes/AbilityForge_AttributeSet.h"
#include "Abilities/Tasks/AbilityTask_WaitAttributeChange.h"
#include "Abilities/Tasks/AbilityTask_WaitInputRelease.h"
#include "Core/AbilityForgeGameplayTags.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"

UAbilityForge_Sprint::UAbilityForge_Sprint()
{
	FGameplayTagContainer Tags = GetAssetTags();
	Tags.AddTag(AbilityForgeTags::Ability_Movement_Sprint);
	SetAssetTags(Tags);

	ActivationOwnedTags.AddTag(AbilityForgeTags::State_Sprint);
	ActivationBlockedTags.AddTag(AbilityForgeTags::State_Crouch);
	ActivationBlockedTags.AddTag(AbilityForgeTags::State_Dash);
}

void UAbilityForge_Sprint::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	auto* Character = ActorInfo ? Cast<ACharacter>(ActorInfo->AvatarActor.Get()) : nullptr;
	auto* CharacterMovement = Character ? Character->GetCharacterMovement() : nullptr;
	auto* ASC = ActorInfo ? ActorInfo->AbilitySystemComponent.Get() : nullptr;

	if (!Character || !CharacterMovement || !ASC || !SprintDrainEffect ||
		!CommitAbility(Handle, ActorInfo, ActivationInfo))
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, false, false);
		return;
	}

	WalkSpeed = CharacterMovement->MaxWalkSpeed;
	CharacterMovement->MaxWalkSpeed = SprintSpeed;
	bSpeedChanged = true;

	if (ActorInfo->IsNetAuthority())
	{
		auto Spec = ASC->MakeOutgoingSpec(SprintDrainEffect, GetAbilityLevel(), ASC->MakeEffectContext());

		if (Spec.IsValid())
		{
			SprintDrainHandle = ASC->ApplyGameplayEffectSpecToSelf(*Spec.Data.Get());
		}

		if (!SprintDrainHandle.IsValid())
		{
			EndAbility(Handle, ActorInfo, ActivationInfo, false, false);
			return;
		}

		auto* StaminaTask = UAbilityTask_WaitAttributeChange::WaitForAttributeChange(this,UAbilityForge_AttributeSet::GetStaminaAttribute(), FGameplayTag(), FGameplayTag(), false);

		if (!StaminaTask)
		{
			EndAbility(Handle, ActorInfo, ActivationInfo, false, false);
			return;
		}

		StaminaTask->OnChange.AddDynamic(this, &ThisClass::OnStaminaChanged);
		StaminaTask->ReadyForActivation();
		OnStaminaChanged();
		if (!IsActive())
		{
			return;
		}
	}

	auto* InputTask = UAbilityTask_WaitInputRelease::WaitInputRelease(this, false);

	if (!InputTask)
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, false, false);
		return;
	}

	InputTask->OnRelease.AddDynamic(this, &ThisClass::OnSprintInputRelease);
	InputTask->ReadyForActivation();
}

void UAbilityForge_Sprint::EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled)
{
	if (bSpeedChanged)
	{
		bSpeedChanged = false;
		auto* Character = ActorInfo ? Cast<ACharacter>(ActorInfo->AvatarActor.Get()) : nullptr;
		auto* CharacterMovement = Character ? Character->GetCharacterMovement() : nullptr;

		if (CharacterMovement)
		{
			CharacterMovement->MaxWalkSpeed = WalkSpeed;
		}
	}

	if (SprintDrainHandle.IsValid())
	{
		const auto oldHandle = SprintDrainHandle;
		SprintDrainHandle.Invalidate();
		if (ActorInfo && ActorInfo->IsNetAuthority())
		{
			if (auto* ASC = ActorInfo->AbilitySystemComponent.Get())
			{
				ASC->RemoveActiveGameplayEffect(oldHandle);
			}
		}
	}

	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
}

void UAbilityForge_Sprint::OnSprintInputRelease(float TimeHeld)
{
	if (!IsActive())
	{
		return;
	}

	EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, false);
}

void UAbilityForge_Sprint::OnStaminaChanged()
{
	if (!IsActive() || !CurrentActorInfo || !CurrentActorInfo->IsNetAuthority())
	{
		return;
	}

	auto* ASC = CurrentActorInfo->AbilitySystemComponent.Get();
	if (ASC && ASC->GetNumericAttribute(UAbilityForge_AttributeSet::GetStaminaAttribute()) <= 0.0f)
	{
		EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, false);
	}
}