// Fill out your copyright notice in the Description page of Project Settings.


#include "Abilities/Abilities/AbilityForge_Dash.h"

#include <filesystem>

#include "AbilitySystemComponent.h"
#include "Core/AbilityForgeGameplayTags.h"
#include "GameFramework/Character.h"

UAbilityForge_Dash::UAbilityForge_Dash()
{
	FGameplayTagContainer Tags = GetAssetTags();
	Tags.AddTag(AbilityForgeTags::Ability_Movement_Dash);
	SetAssetTags(Tags);

	ActivationOwnedTags.AddTag(AbilityForgeTags::State_Dash);
	ActivationBlockedTags.AddTag(AbilityForgeTags::State_Crouch);
}

void UAbilityForge_Dash::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	ACharacter* Character = Cast<ACharacter>(ActorInfo->AvatarActor.Get());
	UAbilitySystemComponent* ASC = ActorInfo->AbilitySystemComponent.Get();
	UAnimInstance* AnimInstance = ActorInfo->GetAnimInstance();

	if (!Character || !ASC || !AnimInstance ||
		!CommitAbility(Handle, ActorInfo, ActivationInfo))
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, false, false);
		return;
	}

	const float Duration = ASC->PlayMontage(this,ActivationInfo,DashMontage,1.0f);

	if (Duration <= 0.0f)
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, false, false);
		return;
	}

	CachedAnimInstance = AnimInstance;

	AnimInstance->OnMontageEnded.AddDynamic(this, &UAbilityForge_Dash::OnDashMontageEnded);

	Character->LaunchCharacter(Character->GetActorForwardVector() * DashStrength, true, false);
}

void UAbilityForge_Dash::EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled)
{
	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);

	if (UAnimInstance* AnimInstance = CachedAnimInstance.Get())
	{
		AnimInstance->OnMontageEnded.RemoveDynamic(this, &UAbilityForge_Dash::OnDashMontageEnded);
	}
	CachedAnimInstance.Reset();

	if (bWasCancelled && ActorInfo)
	{
		UAbilitySystemComponent* ASC = ActorInfo->AbilitySystemComponent.Get();
		if (ASC && ASC->GetAnimatingAbility() == this)
		{
			ASC->CurrentMontageStop();
		}
	}
}

void UAbilityForge_Dash::OnDashMontageEnded(UAnimMontage* Montage, bool bInterrupted)
{
	if (Montage != DashMontage || !IsActive())
	{
		return;
	}

	EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, bInterrupted);
}