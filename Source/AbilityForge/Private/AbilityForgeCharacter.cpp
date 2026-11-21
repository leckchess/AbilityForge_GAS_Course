// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilityForgeCharacter.h"

#include "AbilitySystemComponent.h"
#include "Core/AbilityForge_PlayerState.h"

UAbilitySystemComponent* AAbilityForgeCharacter::GetAbilitySystemComponent() const
{
	const AAbilityForge_PlayerState* PS = Cast<AAbilityForge_PlayerState>(GetPlayerState());
	return PS ? PS->GetAbilitySystemComponent() : nullptr;
}

void AAbilityForgeCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);
	InitAbilitySystemComponentInfo();
}

void AAbilityForgeCharacter::OnRep_PlayerState()
{
	Super::OnRep_PlayerState();
	InitAbilitySystemComponentInfo();
}

void AAbilityForgeCharacter::InitAbilitySystemComponentInfo()
{
	AAbilityForge_PlayerState* PS = Cast<AAbilityForge_PlayerState>(GetPlayerState());
	UAbilitySystemComponent* ASC = PS ? PS->GetAbilitySystemComponent() : nullptr;

	if (!ASC)
	{
		return;
	}

	ASC->InitAbilityActorInfo(PS,this);

	UE_LOG(LogTemp,Log,TEXT("GAS Init -- Authority = %d Local = %d Owner = %s Avatar = %s"),HasAuthority(), IsLocallyControlled(), *GetNameSafe(ASC->GetOwnerActor()), *GetNameSafe(ASC->GetAvatarActor()));
}