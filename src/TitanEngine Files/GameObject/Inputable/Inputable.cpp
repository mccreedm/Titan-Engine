//Inputable.cpp
//MM 2026

#include "Commands/InputRegistrationCommand.h"
#include "Commands/InputDeregistrationCommand.h"
#include "Inputable.h"

//sending to scene, same as other -able classes
#include "../../Scene/SceneManager.h"
#include "../../Scene/Scene.h"
#include "../../Scene/SceneAttorney.h"

Inputable::Inputable()
{
	//irCommand = new InputRegistrationCommand(this, _k, _e);
	//idCommand = new InputDeregistrationCommand(this);
}

/// <summary>
/// deletes both the registration and dereg maps.
/// </summary>
Inputable::~Inputable()
{
	for (auto& it : regMap)
	{
		delete it.second;
	}
	regMap.clear();
	for (auto& it : deregMap)
	{
		delete it.second;
	}
	deregMap.clear();
}

void Inputable::KeyRegistration(AZUL_KEY _k, KeyEvents _e)
{
	std::map<AZUL_KEY, KeyEvents>::iterator it = inputMap.find(_k);
	assert(it == inputMap.end()); //using an assert here because I don't want it to crash on duplicate input necessarily... for now
	SceneAttorney::Input::Register(SceneManager::getCurrScene(), this, _k, _e);
	inputMap[_k] = _e;
}

void Inputable::KeyDeregistration(AZUL_KEY _k, KeyEvents _e)
{
	std::map<AZUL_KEY, KeyEvents>::iterator it = inputMap.find(_k);
	assert(it != inputMap.end()); //using an assert here because I don't want it to crash on duplicate input necessarily... for now
	SceneAttorney::Input::Deregister(SceneManager::getCurrScene(), this, _k, _e);
}

/// <summary>
/// This user function allows keys to be registered for usage by the player through certain gameobjects. See InputKeyboardTutorial .
/// </summary>
void Inputable::SubmitKeyRegistration(AZUL_KEY _k, KeyEvents _e)
{
	std::map<AZUL_KEY, KeyEvents>::iterator it = inputMap.find(_k);
	assert(it == inputMap.end()); //using an assert here because I don't want it to crash on duplicate input necessarily... for now
	irCommand = new InputRegistrationCommand(this, _k, _e);
	SceneAttorney::Input::SubmitCommand(SceneManager::getCurrScene(), irCommand);
	regMap[_k] = irCommand;
}

/// <summary>
/// This user function allows keys to be deregistered from usage by the player through certain gameobjects.  See InputKeyboardTutorial .
/// </summary>
void Inputable::SubmitKeyDeregistration(AZUL_KEY _k, KeyEvents _e)
{
	std::map<AZUL_KEY, KeyEvents>::iterator it = inputMap.find(_k);
	assert(it != inputMap.end()); //using an assert here because I don't want it to crash on duplicate input necessarily... for now
	inputMap.erase(it);
	idCommand = new InputDeregistrationCommand(this, _k, _e);
	SceneAttorney::Input::SubmitCommand(SceneManager::getCurrScene(), idCommand);
	deregMap[_k] = idCommand;
}