//Updatable.cpp
//MM 2026

#include "Updatable.h"
#include "Commands/UpdateRegistrationCommand.h"
#include "Commands/UpdateDeregistrationCommand.h"
#include "../../Scene/SceneManager.h"
#include "../../Scene/Scene.h"
#include "../../Scene/SceneAttorney.h"

/// <summary>
/// \ingroup GameObjectDerivatives
///	currRegState initialized to Deregistered
/// </summary>
Updatable::Updatable()
{
	urCommand = new UpdateRegistrationCommand(this);
	udCommand = new UpdateDeregistrationCommand(this);
	currRegState = RegistrationState::CURRENTLY_DEREGISTERED;
}

Updatable::~Updatable()
{
	delete urCommand;
	delete udCommand;
	currRegState = RegistrationState::CURRENTLY_DEREGISTERED;
}

void Updatable::SceneRegistration()
{
	assert(currRegState == RegistrationState::PENDING_REGISTRATION);
	SceneAttorney::Update::Register(SceneManager::getCurrScene(), this);
	currRegState = RegistrationState::CURRENTLY_REGISTERED;
}

void Updatable::SceneDeregistration()
{
	assert(currRegState == RegistrationState::PENDING_DEREGISTRATION);
	SceneAttorney::Update::Deregister(SceneManager::getCurrScene(), this);
	currRegState = RegistrationState::CURRENTLY_DEREGISTERED;
}

/// <summary>
/// Used by the user to register GameObjects for Update. See UpdatableDrawableTutorial.
/// </summary>
/// <param name="alarmNo"></param>
/// <param name="_t"></param>
void Updatable::SubmitUpdateRegistration()
{
	assert(currRegState == RegistrationState::CURRENTLY_DEREGISTERED);
	SceneAttorney::Update::SubmitCommand(SceneManager::getCurrScene(), urCommand);
	currRegState = RegistrationState::PENDING_REGISTRATION;
}

/// <summary>
/// Used by the user to deregister GameObjects from Update. See UpdatableDrawableTutorial.
/// </summary>
/// <param name="alarmNo"></param>
/// <param name="_t"></param>
void Updatable::SubmitUpdateDeregistration()
{
	assert(currRegState == RegistrationState::CURRENTLY_REGISTERED);
	SceneAttorney::Update::SubmitCommand(SceneManager::getCurrScene(), udCommand);
	currRegState = RegistrationState::PENDING_DEREGISTRATION;
}