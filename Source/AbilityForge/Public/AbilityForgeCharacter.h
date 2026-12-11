// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemInterface.h"
#include "GameFramework/Character.h"
#include "AbilityForgeCharacter.generated.h"

class UAbilityForge_GameplayAbilityBase;
class UInputAction;
struct FOnAttributeChangeData;

UCLASS()
class ABILITYFORGE_API AAbilityForgeCharacter : public ACharacter, public IAbilitySystemInterface
{
	GENERATED_BODY()

public:
	AAbilityForgeCharacter();
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
	virtual void PossessedBy(AController* NewController) override;
	virtual void OnRep_PlayerState() override;
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

private:
	void InitAbilitySystemComponentInfo();
	void OnPlayerHealthChange(const FOnAttributeChangeData& Data);

	void OnDashInput();
	void OnCrouchInputPressed();
	void OnCrouchInputReleased();

protected:
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> DashInputAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> CrouchInputAction;
};
