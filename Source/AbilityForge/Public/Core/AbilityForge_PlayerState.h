// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemInterface.h"
#include "GameFramework/PlayerState.h"
#include "AbilityForge_PlayerState.generated.h"

class UAbilityForge_GameplayAbilityBase;
class UGameplayEffect;
class UAbilityForge_AttributeSet;
class UAbilityForge_ASC;

/**
 * 
 */
UCLASS()
class ABILITYFORGE_API AAbilityForge_PlayerState : public APlayerState, public IAbilitySystemInterface
{
	GENERATED_BODY()

public:
	AAbilityForge_PlayerState();
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;

	void InitDefaultAttributes();
	void InitStartupGameEffects();

	void GrandStartupAbilities();
	
protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "AbilitySystem")
	TObjectPtr<UAbilityForge_ASC> AbilitySystemComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "AbilitySystem")
	TObjectPtr<UAbilityForge_AttributeSet> AttributeSet;

	UPROPERTY(EditDefaultsOnly, Category="Attributes")
	TSubclassOf<UGameplayEffect> DefaultAttributesEffects;

	UPROPERTY(EditDefaultsOnly, Category="Attributes")
	TArray<TSubclassOf<UGameplayEffect>> StartupGameEffects;

	UPROPERTY(EditDefaultsOnly, Category="GAS|Abilities")
	TArray<TSubclassOf<UAbilityForge_GameplayAbilityBase>> StartupAbilities;

	bool bStartupAbilitiesGranted = false;
	bool bStartupGameplayEffectsInitialized = false;
};
