//SingleKeyEventManager.h
//MM 2026

#ifndef _SingleKeyEventManager
#define _SingleKeyEventManager

#include <list>
#include "../KeyEvents.h"
#include "AzulCore.h" //needed for key recognition

class Inputable;
class SingleKeyEventManager
{
private:
	using InputableCollection = std::list<Inputable*>;
	InputableCollection keyPressedList;
	InputableCollection keyReleasedList;
	InputableCollection keyUpList;
	InputableCollection keyDownList;

	AZUL_KEY storedKey; //one key per single manager
	KeyEvents prevState;

public:
	SingleKeyEventManager() = delete; //don't need the default cons here

	SingleKeyEventManager(AZUL_KEY _k);

	SingleKeyEventManager(const SingleKeyEventManager&) = delete; //none for now
	SingleKeyEventManager& operator=(const SingleKeyEventManager&) = delete;
	~SingleKeyEventManager() = default;

	using StorageListRef = InputableCollection::iterator; //just like alarms

	void ProcessKeyEvent();
	void Register(Inputable* _i, KeyEvents _e);
	void Deregister(Inputable* _i, KeyEvents _e);
};

#endif _SingleKeyEventManager
