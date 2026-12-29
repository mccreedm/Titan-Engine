//Inputable.h
//MM 2026

#ifndef _Inputable
#define _Inputable

#include "Managers/SingleKeyEventManager.h"
#include "KeyEvents.h"
#include "../../GameObject/RegistrationState.h"
#include "AzulCore.h"
#include <map> //we'll use a map to detect duplicates, like we do in the asset managers


class InputRegistrationCommand;
class InputDeregistrationCommand;
class Inputable
{
public:
	Inputable();
	Inputable(const Inputable&) = delete; //none for now
	Inputable& operator=(const Inputable&) = delete;
	virtual ~Inputable();

	SingleKeyEventManager::StorageListRef getStorageLR() { return pMyDeleteRef; }

protected:
	virtual void SubmitKeyRegistration(AZUL_KEY _k, KeyEvents _e);
	virtual void SubmitKeyDeregistration(AZUL_KEY _k, KeyEvents _e);
	virtual void KeyPressed(AZUL_KEY _k) { _k; } //calls functions associated with the key
	virtual void KeyReleased(AZUL_KEY _k) { _k; } //calls functions associated with the key
	virtual void KeyDown(AZUL_KEY _k) { _k; }
	virtual void KeyUp(AZUL_KEY _k) { _k; }
private:
	friend class InputableAttorney;
	std::map<AZUL_KEY, KeyEvents> inputMap;
	std::map<AZUL_KEY, InputRegistrationCommand*> regMap;
	std::map<AZUL_KEY, InputDeregistrationCommand*> deregMap;

	SingleKeyEventManager::StorageListRef pMyDeleteRef;

	virtual void KeyRegistration(AZUL_KEY _k, KeyEvents _e);
	virtual void KeyDeregistration(AZUL_KEY _k, KeyEvents _e);
	void setStorageLR(SingleKeyEventManager::StorageListRef _lr) { pMyDeleteRef = _lr; }
	InputRegistrationCommand* irCommand;
	InputDeregistrationCommand* idCommand;

};

#endif _Inputable
