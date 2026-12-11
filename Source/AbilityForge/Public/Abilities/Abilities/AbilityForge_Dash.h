// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/Abilities/AbilityForge_GameplayAbilityBase.h"
#include "AbilityForge_Dash.generated.h"

/**
 * 
 */
UCLASS()
class ABILITYFORGE_API UAbilityForge_Dash : public UAbilityForge_GameplayAbilityBase
{
	GENERATED_BODY()

public:
	UAbilityForge_Dash();
	
protected:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Dash")
	float DashStrength = 1500.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Dash")
	TObjectPtr<UAnimMontage> DashMontage;

	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;
	virtual void EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled) override;

private:
	TWeakObjectPtr<UAnimInstance> CachedAnimInstance;

	UFUNCTION()
	void OnDashMontageEnded(UAnimMontage* Montage, bool bInterrupted);
};
