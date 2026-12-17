// Fill out your copyright notice in the Description page of Project Settings.

#include "UI/AbilityForgeHUDWidget.h"
#include "AbilitySystemComponent.h"
#include "AbilitySystemGlobals.h"
#include "Abilities/Attributes/AbilityForge_AttributeSet.h"
#include "Blueprint/WidgetTree.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/HorizontalBox.h"
#include "Components/HorizontalBoxSlot.h"
#include "Components/Overlay.h"
#include "Components/OverlaySlot.h"
#include "Components/ProgressBar.h"
#include "Components/SizeBox.h"
#include "Components/TextBlock.h"
#include "Components/VerticalBox.h"
#include "Components/VerticalBoxSlot.h"
#include "Core/AbilityForgeGameplayTags.h"
#include "GameFramework/Pawn.h"

namespace
{
	void StyleText(UTextBlock* Text, int32 FontSize)
	{
		FSlateFontInfo Font = Text->GetFont();
		Font.Size = FontSize;
		Text->SetFont(Font);
		Text->SetColorAndOpacity(FSlateColor(FLinearColor::White));
		Text->SetShadowOffset(FVector2D(1.f, 1.f));
		Text->SetShadowColorAndOpacity(FLinearColor(0.f, 0.f, 0.f, 0.75f));
	}
}

void UAbilityForgeHUDWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	if (DashCooldownTags.IsEmpty())
	{
		DashCooldownTags.AddTag(AbilityForgeTags::Cooldown_Movement_Dash);
	}

	// No designer layout (pure C++ class, or an empty Widget Blueprint child) -> build the default one.
	if (WidgetTree && !WidgetTree->RootWidget)
	{
		BuildDefaultLayout();
	}
}

void UAbilityForgeHUDWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

	if (!BoundASC.IsValid() && !TryBindToAbilitySystem())
	{
		return;
	}

	// Stamina is event-driven (attribute delegates). The cooldown needs a per-frame update to animate.
	RefreshDashCooldown();
}

void UAbilityForgeHUDWidget::NativeDestruct()
{
	UnbindFromAbilitySystem();
	Super::NativeDestruct();
}

// ---------------------------------------------------------------------------
// Ability System binding
// ---------------------------------------------------------------------------

bool UAbilityForgeHUDWidget::TryBindToAbilitySystem()
{
	// The ASC lives on the character in this project.
	UAbilitySystemComponent* ASC = UAbilitySystemGlobals::GetAbilitySystemComponentFromActor(GetOwningPlayerPawn());
	if (!ASC)
	{
		return false;
	}

	BoundASC = ASC;

	HealthChangedHandle = ASC->GetGameplayAttributeValueChangeDelegate(UAbilityForge_AttributeSet::GetHealthAttribute())
		.AddUObject(this, &UAbilityForgeHUDWidget::OnHealthAttributeChanged);
	MaxHealthChangedHandle = ASC->GetGameplayAttributeValueChangeDelegate(UAbilityForge_AttributeSet::GetMaxHealthAttribute())
		.AddUObject(this, &UAbilityForgeHUDWidget::OnHealthAttributeChanged);

	StaminaChangedHandle = ASC->GetGameplayAttributeValueChangeDelegate(UAbilityForge_AttributeSet::GetStaminaAttribute())
		.AddUObject(this, &UAbilityForgeHUDWidget::OnStaminaAttributeChanged);
	MaxStaminaChangedHandle = ASC->GetGameplayAttributeValueChangeDelegate(UAbilityForge_AttributeSet::GetMaxStaminaAttribute())
		.AddUObject(this, &UAbilityForgeHUDWidget::OnStaminaAttributeChanged);

	RefreshHealth();
	RefreshStamina();
	RefreshDashCooldown();
	return true;
}

void UAbilityForgeHUDWidget::UnbindFromAbilitySystem()
{
	if (UAbilitySystemComponent* ASC = BoundASC.Get())
	{
		ASC->GetGameplayAttributeValueChangeDelegate(UAbilityForge_AttributeSet::GetHealthAttribute()).Remove(HealthChangedHandle);
		ASC->GetGameplayAttributeValueChangeDelegate(UAbilityForge_AttributeSet::GetMaxHealthAttribute()).Remove(MaxHealthChangedHandle);
		ASC->GetGameplayAttributeValueChangeDelegate(UAbilityForge_AttributeSet::GetStaminaAttribute()).Remove(StaminaChangedHandle);
		ASC->GetGameplayAttributeValueChangeDelegate(UAbilityForge_AttributeSet::GetMaxStaminaAttribute()).Remove(MaxStaminaChangedHandle);
	}
	BoundASC.Reset();
}

void UAbilityForgeHUDWidget::OnHealthAttributeChanged(const FOnAttributeChangeData& Data)
{
	RefreshHealth();
}

void UAbilityForgeHUDWidget::OnStaminaAttributeChanged(const FOnAttributeChangeData& Data)
{
	RefreshStamina();
}

// ---------------------------------------------------------------------------
// Refresh
// ---------------------------------------------------------------------------

void UAbilityForgeHUDWidget::RefreshHealth()
{
	const UAbilitySystemComponent* ASC = BoundASC.Get();
	if (!ASC)
	{
		return;
	}

	const float Health = ASC->GetNumericAttribute(UAbilityForge_AttributeSet::GetHealthAttribute());
	const float MaxHealth = ASC->GetNumericAttribute(UAbilityForge_AttributeSet::GetMaxHealthAttribute());
	const float Percent = MaxHealth > 0.f ? FMath::Clamp(Health / MaxHealth, 0.f, 1.f) : 0.f;

	if (HealthBar)
	{
		HealthBar->SetPercent(Percent);
		HealthBar->SetFillColorAndOpacity(Percent <= LowHealthThreshold ? LowHealthColor : HealthColor);
	}

	if (HealthText)
	{
		HealthText->SetText(FText::FromString(FString::Printf(TEXT("HEALTH  %d / %d"),
			FMath::RoundToInt(Health), FMath::RoundToInt(MaxHealth))));
	}
}

void UAbilityForgeHUDWidget::RefreshStamina()
{
	const UAbilitySystemComponent* ASC = BoundASC.Get();
	if (!ASC)
	{
		return;
	}

	const float Stamina = ASC->GetNumericAttribute(UAbilityForge_AttributeSet::GetStaminaAttribute());
	const float MaxStamina = ASC->GetNumericAttribute(UAbilityForge_AttributeSet::GetMaxStaminaAttribute());

	if (StaminaBar)
	{
		StaminaBar->SetPercent(MaxStamina > 0.f ? Stamina / MaxStamina : 0.f);
	}

	if (StaminaText)
	{
		StaminaText->SetText(FText::FromString(FString::Printf(TEXT("STAMINA  %d / %d"),
			FMath::RoundToInt(Stamina), FMath::RoundToInt(MaxStamina))));
	}
}

void UAbilityForgeHUDWidget::RefreshDashCooldown()
{
	const UAbilitySystemComponent* ASC = BoundASC.Get();
	if (!ASC)
	{
		return;
	}

	// Find the active cooldown effect(s) that grant the dash cooldown tag.
	float TimeRemaining = 0.f;
	float Duration = 0.f;

	const FGameplayEffectQuery Query = FGameplayEffectQuery::MakeQuery_MatchAnyOwningTags(DashCooldownTags);
	for (const TPair<float, float>& RemainingAndDuration : ASC->GetActiveEffectsTimeRemainingAndDuration(Query))
	{
		if (RemainingAndDuration.Key > TimeRemaining)
		{
			TimeRemaining = RemainingAndDuration.Key;
			Duration = RemainingAndDuration.Value;
		}
	}

	const bool bOnCooldown = TimeRemaining > 0.f && Duration > 0.f;

	if (DashCooldownBar)
	{
		// Drains from full to empty as the cooldown counts down.
		DashCooldownBar->SetPercent(bOnCooldown ? TimeRemaining / Duration : 1.f);
		DashCooldownBar->SetFillColorAndOpacity(bOnCooldown ? DashCooldownColor : DashReadyColor);
	}

	if (DashCooldownText)
	{
		if (bOnCooldown)
		{
			FNumberFormattingOptions Format;
			Format.MinimumFractionalDigits = 1;
			Format.MaximumFractionalDigits = 1;
			DashCooldownText->SetText(FText::AsNumber(TimeRemaining, &Format));
		}
		else
		{
			DashCooldownText->SetText(FText::FromString(TEXT("DASH\n[X]")));
		}
	}
}

// ---------------------------------------------------------------------------
// Default layout (bottom-left):  [ DASH ]  HEALTH 100 / 100
//                                [ slot ]  [=========bar=========]
//                                          STAMINA 100 / 100
//                                          [=========bar=========]
// ---------------------------------------------------------------------------

void UAbilityForgeHUDWidget::BuildDefaultLayout()
{
	UCanvasPanel* RootCanvas = WidgetTree->ConstructWidget<UCanvasPanel>(UCanvasPanel::StaticClass(), TEXT("RootCanvas"));
	WidgetTree->RootWidget = RootCanvas;

	UHorizontalBox* Row = WidgetTree->ConstructWidget<UHorizontalBox>(UHorizontalBox::StaticClass(), TEXT("AbilityRow"));
	if (UCanvasPanelSlot* RowSlot = RootCanvas->AddChildToCanvas(Row))
	{
		RowSlot->SetAnchors(FAnchors(0.f, 1.f));       // bottom-left
		RowSlot->SetAlignment(FVector2D(0.f, 1.f));
		RowSlot->SetPosition(FVector2D(40.f, -40.f));
		RowSlot->SetAutoSize(true);
	}

	// --- Dash cooldown slot: vertical bar that drains + countdown number on top ---
	USizeBox* DashBox = WidgetTree->ConstructWidget<USizeBox>(USizeBox::StaticClass(), TEXT("DashSlotSize"));
	DashBox->SetWidthOverride(72.f);
	DashBox->SetHeightOverride(72.f);
	if (UHorizontalBoxSlot* DashSlot = Row->AddChildToHorizontalBox(DashBox))
	{
		DashSlot->SetVerticalAlignment(VAlign_Bottom);
		DashSlot->SetPadding(FMargin(0.f, 0.f, 16.f, 0.f));
	}

	UOverlay* DashOverlay = WidgetTree->ConstructWidget<UOverlay>(UOverlay::StaticClass(), TEXT("DashSlotOverlay"));
	DashBox->AddChild(DashOverlay);

	DashCooldownBar = WidgetTree->ConstructWidget<UProgressBar>(UProgressBar::StaticClass(), TEXT("DashCooldownBar"));
	DashCooldownBar->SetBarFillType(EProgressBarFillType::BottomToTop);
	DashCooldownBar->SetFillColorAndOpacity(DashReadyColor);
	DashCooldownBar->SetPercent(1.f);
	if (UOverlaySlot* BarSlot = DashOverlay->AddChildToOverlay(DashCooldownBar))
	{
		BarSlot->SetHorizontalAlignment(HAlign_Fill);
		BarSlot->SetVerticalAlignment(VAlign_Fill);
	}

	DashCooldownText = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("DashCooldownText"));
	StyleText(DashCooldownText, 16);
	DashCooldownText->SetJustification(ETextJustify::Center);
	DashCooldownText->SetText(FText::FromString(TEXT("DASH\n[X]")));
	if (UOverlaySlot* TextSlot = DashOverlay->AddChildToOverlay(DashCooldownText))
	{
		TextSlot->SetHorizontalAlignment(HAlign_Center);
		TextSlot->SetVerticalAlignment(VAlign_Center);
	}

	// --- Bars column: health on top, stamina below (label above each bar) ---
	UVerticalBox* StaminaColumn = WidgetTree->ConstructWidget<UVerticalBox>(UVerticalBox::StaticClass(), TEXT("StaminaColumn"));
	if (UHorizontalBoxSlot* ColumnSlot = Row->AddChildToHorizontalBox(StaminaColumn))
	{
		ColumnSlot->SetVerticalAlignment(VAlign_Bottom);
	}

	// --- Health ---
	HealthText = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("HealthText"));
	StyleText(HealthText, 14);
	HealthText->SetText(FText::FromString(TEXT("HEALTH")));
	if (UVerticalBoxSlot* TextSlot = StaminaColumn->AddChildToVerticalBox(HealthText))
	{
		TextSlot->SetPadding(FMargin(0.f, 0.f, 0.f, 4.f));
	}

	USizeBox* HealthSize = WidgetTree->ConstructWidget<USizeBox>(USizeBox::StaticClass(), TEXT("HealthBarSize"));
	HealthSize->SetWidthOverride(280.f);
	HealthSize->SetHeightOverride(18.f);
	if (UVerticalBoxSlot* BarSlot = StaminaColumn->AddChildToVerticalBox(HealthSize))
	{
		BarSlot->SetPadding(FMargin(0.f, 0.f, 0.f, 8.f));
	}

	HealthBar = WidgetTree->ConstructWidget<UProgressBar>(UProgressBar::StaticClass(), TEXT("HealthBar"));
	HealthBar->SetFillColorAndOpacity(HealthColor);
	HealthBar->SetPercent(1.f);
	HealthSize->AddChild(HealthBar);

	// --- Stamina ---
	StaminaText = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("StaminaText"));
	StyleText(StaminaText, 14);
	StaminaText->SetText(FText::FromString(TEXT("STAMINA")));
	if (UVerticalBoxSlot* TextSlot = StaminaColumn->AddChildToVerticalBox(StaminaText))
	{
		TextSlot->SetPadding(FMargin(0.f, 0.f, 0.f, 4.f));
	}

	USizeBox* StaminaSize = WidgetTree->ConstructWidget<USizeBox>(USizeBox::StaticClass(), TEXT("StaminaBarSize"));
	StaminaSize->SetWidthOverride(280.f);
	StaminaSize->SetHeightOverride(18.f);
	StaminaColumn->AddChildToVerticalBox(StaminaSize);

	StaminaBar = WidgetTree->ConstructWidget<UProgressBar>(UProgressBar::StaticClass(), TEXT("StaminaBar"));
	StaminaBar->SetFillColorAndOpacity(StaminaColor);
	StaminaBar->SetPercent(1.f);
	StaminaSize->AddChild(StaminaBar);
}
