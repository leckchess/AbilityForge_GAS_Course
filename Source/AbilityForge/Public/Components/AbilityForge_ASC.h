// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "AbilityForge_ASC.generated.h"

/**
 * 
 */
UCLASS()
class ABILITYFORGE_API UAbilityForge_ASC : public UAbilitySystemComponent
{
	GENERATED_BODY()

public:
	bool ActivateAbilityByTag(const FGameplayTag& AbilityTag);
	void CancelAbilityByTag(const FGameplayTag& AbilityTag);
	void ApplyEffectToSelf(TSubclassOf<UGameplayEffect> Effect, int32 Level = 1);


	void PressAbilityInput(const FGameplayTag& AbilityTag);
	void ReleaseAbilityInput(const FGameplayTag& AbilityTag);
};
