// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "NativeGameplayTags.h"

namespace  AbilityForgeTags
{
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Ability_Movement_Dash);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Ability_Movement_Crouch);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Ability_Movement_Sprint);

	UE_DECLARE_GAMEPLAY_TAG_EXTERN(State_Dash);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(State_Crouch);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(State_Sprint);

	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Cooldown_Movement_Dash);
}