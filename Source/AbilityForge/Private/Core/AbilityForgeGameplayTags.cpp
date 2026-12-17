// Fill out your copyright notice in the Description page of Project Settings.


#include "Core/AbilityForgeGameplayTags.h"

namespace  AbilityForgeTags
{
	UE_DEFINE_GAMEPLAY_TAG(Ability_Movement_Dash, "Ability.Movement.Dash");
	UE_DEFINE_GAMEPLAY_TAG(Ability_Movement_Crouch, "Ability.Movement.Crouch");
	UE_DEFINE_GAMEPLAY_TAG(Ability_Movement_Sprint, "Ability.Movement.Sprint");

	UE_DEFINE_GAMEPLAY_TAG(State_Dash, "State.Dash");
	UE_DEFINE_GAMEPLAY_TAG(State_Crouch, "State.Crouch");
	UE_DEFINE_GAMEPLAY_TAG(State_Sprint, "State.Sprint");
	
	UE_DEFINE_GAMEPLAY_TAG(Cooldown_Movement_Dash, "Cooldown.Movement.Dash");
}