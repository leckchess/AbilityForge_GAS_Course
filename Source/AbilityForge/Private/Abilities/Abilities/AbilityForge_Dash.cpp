// Fill out your copyright notice in the Description page of Project Settings.


#include "Abilities/Abilities/AbilityForge_Dash.h"

#include <filesystem>

#include "AbilitySystemComponent.h"
#include "Abilities/Tasks/AbilityTask_ApplyRootMotionConstantForce.h"
#include "Abilities/Tasks/AbilityTask_PlayAnimAndWait.h"
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"
#include "Core/AbilityForgeGameplayTags.h"
#include "GameFramework/Character.h"

UAbilityForge_Dash::UAbilityForge_Dash()
{
	FGameplayTagContainer Tags = GetAssetTags();
	Tags.AddTag(AbilityForgeTags::Ability_Movement_Dash);
	SetAssetTags(Tags);

	ActivationOwnedTags.AddTag(AbilityForgeTags::State_Dash);
	ActivationBlockedTags.AddTag(AbilityForgeTags::State_Crouch);
	ActivationBlockedTags.AddTag(AbilityForgeTags::State_Sprint);
}

void UAbilityForge_Dash::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	ACharacter* Character = Cast<ACharacter>(ActorInfo->AvatarActor.Get());

	if (!Character ||
		!CommitAbility(Handle, ActorInfo, ActivationInfo))
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, false, false);
		return;
	}

	UAbilityTask_PlayMontageAndWait* Task = UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(
		this, NAME_None, DashMontage, 1.0f, NAME_None, true);

	if (!Task)
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, false, false);
		return;
	}

	Task->OnCompleted.AddDynamic(this, &ThisClass::OnDashCompleted);
	Task->OnInterrupted.AddDynamic(this, &ThisClass::OnDashInterrupted);
	Task->OnCancelled.AddDynamic(this, &ThisClass::OnDashInterrupted);

	Task->ReadyForActivation();

	UAbilityTask_ApplyRootMotionConstantForce* MoveTask = UAbilityTask_ApplyRootMotionConstantForce::ApplyRootMotionConstantForce(
		this, NAME_None, Character->GetActorForwardVector(),
		DashStrength, DashDuration, false, nullptr,
		ERootMotionFinishVelocityMode::SetVelocity, FVector::ZeroVector,
		0.0f, false);

	if (!MoveTask)
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, false, false);
		return;
	}

	MoveTask->ReadyForActivation();

}

void UAbilityForge_Dash::OnDashCompleted()
{
	if (!IsActive())
	{
		return;
	}

	EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, false);
}

void UAbilityForge_Dash::OnDashInterrupted()
{
	if (!IsActive())
	{
		return;
	}

	EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, false);
}