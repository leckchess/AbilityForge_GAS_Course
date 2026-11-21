// Fill out your copyright notice in the Description page of Project Settings.


#include "Core/AbilityForge_PlayerState.h"

#include "Components/AbilityForge_ASC.h"

AAbilityForge_PlayerState::AAbilityForge_PlayerState()
{
	AbilitySystemComponent = CreateDefaultSubobject<UAbilityForge_ASC>(TEXT("AbilitySystemComponent"));
	AbilitySystemComponent->SetIsReplicated(true);
	AbilitySystemComponent->SetReplicationMode(EGameplayEffectReplicationMode::Mixed);
	SetNetUpdateFrequency(30.f);
}

UAbilitySystemComponent* AAbilityForge_PlayerState::GetAbilitySystemComponent() const
{
	return AbilitySystemComponent;
}