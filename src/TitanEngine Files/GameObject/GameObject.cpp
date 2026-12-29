//GameObject.cpp
//MM 2026

#include "GameObject.h"
#include "GameObjectAttorney.h"
#include "./Lifecycle/GameObjectEntryCommand.h"
#include "./Lifecycle/GameObjectExitCommand.h"

//need scene here
#include "../Scene/Scene.h"
#include "../Scene/SceneAttorney.h"
#include "../Scene/SceneManager.h"

GameObject::GameObject()
{
	gEntCmd = new GameObjectEntryCommand(this);
	gExCmd = new GameObjectExitCommand(this);
	currState = RegistrationState::CURRENTLY_DEREGISTERED; //init to deregistered
}

GameObject::~GameObject()
{
	delete gEntCmd;
	delete gExCmd;
}

/// <summary>
/// Accessed by the user to request entry. See GOLifeCycleTutorial .
/// </summary>
void GameObject::SubmitEntry()
{
	assert(currState == RegistrationState::CURRENTLY_DEREGISTERED);
	SceneAttorney::GamObject::SubmitCommand(SceneManager::getCurrScene(), gEntCmd);
	currState = RegistrationState::PENDING_REGISTRATION;
}

/// <summary>
/// Accessed by the user to request exit. See GOLifeCycleTutorial .
/// </summary>
void GameObject::SubmitExit()
{
	if (currState != RegistrationState::CURRENTLY_REGISTERED) return; //allows it to intake all exit commands, but ONLY performs the first
	SceneAttorney::GamObject::SubmitCommand(SceneManager::getCurrScene(), gExCmd);
	currState = RegistrationState::PENDING_DEREGISTRATION;
}

/// <summary>
/// Only accessed via attorney.
/// </summary>
void GameObject::ConnectToScene()
{
	assert(currState == RegistrationState::PENDING_REGISTRATION);
	currState = RegistrationState::CURRENTLY_REGISTERED;
	this->SceneEntry();
}

/// <summary>
/// Only accessed via attorney.
/// </summary>
void GameObject::DisconnectFromScene()
{
	assert(currState == RegistrationState::PENDING_DEREGISTRATION);
	this->SceneExit();
	currState = RegistrationState::CURRENTLY_DEREGISTERED;
}

void GameObject::SceneEntry()
{
	//user defined
}

void GameObject::SceneExit()
{
	//user defined
}