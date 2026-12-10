// Fill out your copyright notice in the Description page of Project Settings.


#include "Core/AbilityForge_PlayerState.h"

#include "Abilities/Abilities/AbilityForge_GameplayAbilityBase.h"
#include "Abilities/Attributes/AbilityForge_AttributeSet.h"
#include "Components/AbilityForge_ASC.h"

AAbilityForge_PlayerState::AAbilityForge_PlayerState()
{
	AbilitySystemComponent = CreateDefaultSubobject<UAbilityForge_ASC>(TEXT("AbilitySystemComponent"));
	AbilitySystemComponent->SetIsReplicated(true);
	AbilitySystemComponent->SetReplicationMode(EGameplayEffectReplicationMode::Mixed);
	SetNetUpdateFrequency(30.f);

	AttributeSet = CreateDefaultSubobject<UAbilityForge_AttributeSet>(TEXT("AttributeSet"));
}

UAbilitySystemComponent* AAbilityForge_PlayerState::GetAbilitySystemComponent() const
{
	return AbilitySystemComponent;
}

void AAbilityForge_PlayerState::InitDefaultAttributes()
{
	if (!HasAuthority() || !AbilitySystemComponent || !DefaultAttributesEffects)
	{
		return;
	}

	FGameplayEffectContextHandle Context = AbilitySystemComponent->MakeEffectContext();
	FGameplayEffectSpecHandle Spec = AbilitySystemComponent->MakeOutgoingSpec(DefaultAttributesEffects, 1.0f, Context);
	AbilitySystemComponent->ApplyGameplayEffectSpecToSelf(*Spec.Data.Get());
}

void AAbilityForge_PlayerState::GrandStartupAbilities()
{
	if (!HasAuthority() || !AbilitySystemComponent)
	{
		return;
	}

	for (const auto& Ability : StartupAbilities)
	{
		if (!Ability)
		{
			continue;
		}

		FGameplayAbilitySpec AbilitySpec(Ability,1);
		AbilitySystemComponent->GiveAbility(AbilitySpec);
	}

	bStartupAbilitiesGranted = true;
}