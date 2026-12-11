// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/AbilityForge_ASC.h"

bool UAbilityForge_ASC::ActivateAbilityByTag(const FGameplayTag& AbilityTag)
{
	if (!AbilityTag.IsValid())
	{
		return false;
	}

	FGameplayTagContainer Tags;
	Tags.AddTag(AbilityTag);
	return TryActivateAbilitiesByTag(Tags);
}

void UAbilityForge_ASC::CancelAbilityByTag(const FGameplayTag& AbilityTag)
{
	if (!AbilityTag.IsValid())
	{
		return;
	}

	FGameplayTagContainer Tags;
	Tags.AddTag(AbilityTag);
	CancelAbilities(&Tags);
}