// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "GameplayTagContainer.h"
#include "AbilityForgeHUDWidget.generated.h"

class UAbilitySystemComponent;
class UProgressBar;
class UTextBlock;
struct FOnAttributeChangeData;

/**
 * Gameplay HUD: stamina bar + dash cooldown countdown.
 *
 * Works with no widget asset: if there is no designer layout, a default layout is built in C++.
 * To restyle it, create a Widget Blueprint child of this class and add widgets with the SAME names
 * (StaminaBar, StaminaText, DashCooldownBar, DashCooldownText). They bind automatically.
 */
UCLASS()
class ABILITYFORGE_API UAbilityForgeHUDWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeOnInitialized() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;
	virtual void NativeDestruct() override;

	// --- Optional designer bindings (created in C++ when missing) ---

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UProgressBar> StaminaBar;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> StaminaText;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UProgressBar> DashCooldownBar;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> DashCooldownText;

	// --- Style ---

	UPROPERTY(EditAnywhere, Category = "HUD|Style")
	FLinearColor StaminaColor = FLinearColor(0.15f, 0.85f, 0.35f);

	UPROPERTY(EditAnywhere, Category = "HUD|Style")
	FLinearColor DashReadyColor = FLinearColor(0.2f, 0.55f, 1.f);

	UPROPERTY(EditAnywhere, Category = "HUD|Style")
	FLinearColor DashCooldownColor = FLinearColor(0.35f, 0.35f, 0.4f);

	/** Cooldown tags the dash slot watches */
	UPROPERTY(EditAnywhere, Category = "HUD")
	FGameplayTagContainer DashCooldownTags;

private:
	void BuildDefaultLayout();

	/** Finds the ASC on the owning player's pawn. Returns false until it's ready (it can arrive late on clients). */
	bool TryBindToAbilitySystem();
	void UnbindFromAbilitySystem();

	void OnStaminaAttributeChanged(const FOnAttributeChangeData& Data);
	void RefreshStamina();
	void RefreshDashCooldown();

	TWeakObjectPtr<UAbilitySystemComponent> BoundASC;
	FDelegateHandle StaminaChangedHandle;
	FDelegateHandle MaxStaminaChangedHandle;
};
