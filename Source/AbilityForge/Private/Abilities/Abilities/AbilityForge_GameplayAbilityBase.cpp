// Fill out your copyright notice in the Description page of Project Settings.


#include "Abilities/Abilities/AbilityForge_GameplayAbilityBase.h"

UAbilityForge_GameplayAbilityBase::UAbilityForge_GameplayAbilityBase()
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
	NetExecutionPolicy = EGameplayAbilityNetExecutionPolicy::LocalPredicted;
}