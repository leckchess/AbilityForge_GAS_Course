// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/Abilities/AbilityForge_GameplayAbilityBase.h"
#include "AbilityForge_Sprint.generated.h"

/**
 * 
 */
UCLASS()
class ABILITYFORGE_API UAbilityForge_Sprint : public UAbilityForge_GameplayAbilityBase
{
	GENERATED_BODY()

public:
	UAbilityForge_Sprint();

protected:
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;
	virtual void EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled) override;

private:
	UFUNCTION()
	void OnSprintInputRelease(float TimeHeld);

	UFUNCTION()
	void OnStaminaChanged();

protected:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Sprint")
	float SprintSpeed = 850.f;

	UPROPERTY(EditdefaultsOnly, BlueprintReadOnly, Category = "Sprint|GameplayEffect")
	TSubclassOf<UGameplayEffect> SprintDrainEffect;


private:
	float WalkSpeed = 0.0f;
	bool bSpeedChanged = false;

	FActiveGameplayEffectHandle SprintDrainHandle;
	
};
