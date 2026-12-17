// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemInterface.h"
#include "GameFramework/Character.h"
#include "AbilityForgeCharacter.generated.h"

class UAbilityForgeHUDWidget;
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

protected:
	virtual void PossessedBy(AController* NewController) override;
	virtual void NotifyControllerChanged() override;
	virtual void OnRep_PlayerState() override;
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	
private:
	void InitAbilitySystemComponentInfo();
	void OnPlayerHealthChange(const FOnAttributeChangeData& Data);

	void OnDashInput();
	void OnCrouchInputPressed();
	void OnCrouchInputReleased();

	void OnSprintInputPressed();
	void OnSprintInputReleased();

	void CreateHUD();

protected:
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> DashInputAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> CrouchInputAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> SprintInputAction;

	UPROPERTY(EditAnywhere, Category = "UI")
	TSubclassOf<UAbilityForgeHUDWidget> HUDWidgetClass;

private:
	UPROPERTY()
	TObjectPtr<UAbilityForgeHUDWidget> HUDWidget;
};
