//Updatable.h
//MM 2026

#ifndef _Updatable
#define _Updatable

#include "../RegistrationState.h"
#include "UpdatableManager.h"

class UpdateRegistrationCommand;
class UpdateDeregistrationCommand;
class Updatable
{
public:
	Updatable();
	Updatable(const Updatable&) = delete; //none for now
	Updatable& operator=(const Updatable&) = delete;
	virtual ~Updatable();

	void SubmitUpdateRegistration();
	void SubmitUpdateDeregistration();

	UpdatableManager::StorageListRef getStorageLR() { return pMyDeleteRef; }

private:
	friend class UpdatableAttorney;
	virtual void Update() {};
	virtual void SceneRegistration();
	virtual void SceneDeregistration();

	UpdatableManager::StorageListRef pMyDeleteRef;

	void setStorageLR(UpdatableManager::StorageListRef _lr) { pMyDeleteRef = _lr; }

	UpdateRegistrationCommand* urCommand;
	UpdateDeregistrationCommand* udCommand;
	RegistrationState currRegState;
};
#endif _Updatable