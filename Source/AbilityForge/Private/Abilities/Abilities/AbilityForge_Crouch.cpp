// Fill out your copyright notice in the Description page of Project Settings.


#include "Abilities/Abilities/AbilityForge_Crouch.h"

#include "Abilities/Tasks/AbilityTask_WaitAbilityActivate.h"
#include "Abilities/Tasks/AbilityTask_WaitInputRelease.h"
#include "Core/AbilityForgeGameplayTags.h"
#include "GameFramework/Character.h"

UAbilityForge_Crouch::UAbilityForge_Crouch()
{
	FGameplayTagContainer Tags = GetAssetTags();
	Tags.AddTag(AbilityForgeTags::Ability_Movement_Crouch);
	SetAssetTags(Tags);

	ActivationOwnedTags.AddTag(AbilityForgeTags::State_Crouch);
	ActivationBlockedTags.AddTag(AbilityForgeTags::State_Dash);
	ActivationBlockedTags.AddTag(AbilityForgeTags::State_Sprint);
}

bool UAbilityForge_Crouch::CanActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayTagContainer* SourceTags, const FGameplayTagContainer* TargetTags, FGameplayTagContainer* OptionalRelevantTags) const
{
	const ACharacter* Character = ActorInfo ? Cast<ACharacter>(ActorInfo->AvatarActor.Get()) : nullptr;

	if (Character)
	{
		return  Character->CanCrouch() && Super::CanActivateAbility(Handle, ActorInfo, SourceTags, TargetTags, OptionalRelevantTags);
	}
	
	return Super::CanActivateAbility(Handle, ActorInfo, SourceTags, TargetTags, OptionalRelevantTags);
}

void UAbilityForge_Crouch::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	ACharacter* Character = ActorInfo ? Cast<ACharacter>(ActorInfo->AvatarActor.Get()) : nullptr;
	if (!Character || !CommitAbility(Handle,ActorInfo,ActivationInfo))
	{
		EndAbility(Handle,ActorInfo,ActivationInfo,false,false);
		return;
	}

	auto Task = UAbilityTask_WaitInputRelease::WaitInputRelease(this, false);

	if (!Task)
	{
		EndAbility(Handle,ActorInfo,ActivationInfo,false,false);
		return;
	}

	Task->OnRelease.AddDynamic(this, &ThisClass::OnCrouchInputReleased);

	Task->ReadyForActivation();

	Character->Crouch();
}

void UAbilityForge_Crouch::EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled)
{
	ACharacter* Character = ActorInfo ? Cast<ACharacter>(ActorInfo->AvatarActor.Get()) : nullptr;

	if (Character)
	{
		Character->UnCrouch();
	}
	
	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
}

void UAbilityForge_Crouch::OnCrouchInputReleased(float TimeHeld)
{
	if (!IsActive())
	{
		return;
	}

	EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, false);
}