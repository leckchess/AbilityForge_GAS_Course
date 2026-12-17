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
 * Gameplay HUD: health bar + stamina bar + dash cooldown countdown.
 *
 * Works with no widget asset: if there is no designer layout, a default layout is built in C++.
 * To restyle it, create a Widget Blueprint child of this class and add widgets with the SAME names
 * (HealthBar, HealthText, StaminaBar, StaminaText, DashCooldownBar, DashCooldownText). They bind automatically.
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
	TObjectPtr<UProgressBar> HealthBar;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> HealthText;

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
	FLinearColor HealthColor = FLinearColor(0.85f, 0.15f, 0.15f);

	/** Health bar switches to this color at or below LowHealthThreshold */
	UPROPERTY(EditAnywhere, Category = "HUD|Style")
	FLinearColor LowHealthColor = FLinearColor(1.f, 0.55f, 0.f);

	/** Fraction of max health (0-1) at which the bar uses LowHealthColor */
	UPROPERTY(EditAnywhere, Category = "HUD|Style", meta = (ClampMin = "0", ClampMax = "1"))
	float LowHealthThreshold = 0.25f;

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

	void OnHealthAttributeChanged(const FOnAttributeChangeData& Data);
	void OnStaminaAttributeChanged(const FOnAttributeChangeData& Data);
	void RefreshHealth();
	void RefreshStamina();
	void RefreshDashCooldown();

	TWeakObjectPtr<UAbilitySystemComponent> BoundASC;
	FDelegateHandle HealthChangedHandle;
	FDelegateHandle MaxHealthChangedHandle;
	FDelegateHandle StaminaChangedHandle;
	FDelegateHandle MaxStaminaChangedHandle;
};
