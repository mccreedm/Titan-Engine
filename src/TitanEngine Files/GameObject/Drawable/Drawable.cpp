//Drawable.cpp
//MM 2026

#include "Drawable.h"
#include "Commands/DrawRegistrationCommand.h"
#include "Commands/DrawDeregistrationCommand.h"
#include "../../Scene/SceneManager.h"
#include "../../Scene/Scene.h"
#include "../../Scene/SceneAttorney.h"

/// <summary>
/// \ingroup GameObjectDerivatives
///	currRegState initialized to Deregistered
/// </summary>
Drawable::Drawable()
{
	drCommand = new DrawRegistrationCommand(this);
	ddCommand = new DrawDeregistrationCommand(this);
	currRegState = RegistrationState::CURRENTLY_DEREGISTERED;
}

Drawable::~Drawable()
{
	delete drCommand;
	delete ddCommand;
	currRegState = RegistrationState::CURRENTLY_DEREGISTERED;
}

void Drawable::SceneRegistration()
{
	assert(currRegState == RegistrationState::PENDING_REGISTRATION);
	SceneAttorney::Draw::Register(SceneManager::getCurrScene(), this);
	currRegState = RegistrationState::CURRENTLY_REGISTERED;
}

void Drawable::SceneDeregistration()
{
	assert(currRegState == RegistrationState::PENDING_DEREGISTRATION);
	SceneAttorney::Draw::Deregister(SceneManager::getCurrScene(), this);
	currRegState = RegistrationState::CURRENTLY_DEREGISTERED;
}

/// <summary>
/// Used by the user to register GameObjects for Draw. See UpdatableDrawableTutorial.
/// </summary>
/// <param name="alarmNo"></param>
/// <param name="_t"></param>
void Drawable::SubmitDrawRegistration()
{
	assert(currRegState == RegistrationState::CURRENTLY_DEREGISTERED);
	SceneAttorney::Draw::SubmitCommand(SceneManager::getCurrScene(), drCommand);
	currRegState = RegistrationState::PENDING_REGISTRATION;
}

/// <summary>
/// Used by the user to deregister GameObjects from Draw. See UpdatableDrawableTutorial.
/// </summary>
/// <param name="alarmNo"></param>
/// <param name="_t"></param>
void Drawable::SubmitDrawDeregistration()
{
	assert(currRegState == RegistrationState::CURRENTLY_REGISTERED);
	SceneAttorney::Draw::SubmitCommand(SceneManager::getCurrScene(), ddCommand);
	currRegState = RegistrationState::PENDING_DEREGISTRATION;
}