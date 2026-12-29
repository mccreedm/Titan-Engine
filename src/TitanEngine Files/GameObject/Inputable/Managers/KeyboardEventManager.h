//KeyboardEventManager.h
//MM 2026

#ifndef _KeyboardEventManager
#define _KeyboardEventManager

#include <map>
#include "../KeyEvents.h"
#include "AzulCore.h" //needed for key recognition

class SingleKeyEventManager;
class Inputable;
class KeyboardEventManager
{
private:
	using MapKeyManager = std::map<AZUL_KEY, SingleKeyEventManager*>;
	MapKeyManager singleKeyMap;

public:
	KeyboardEventManager() = default;
	KeyboardEventManager(const KeyboardEventManager&) = delete; //none for now
	KeyboardEventManager& operator=(const KeyboardEventManager&) = delete;
	~KeyboardEventManager();

	void ProcessKeyEvents();
	void Register(Inputable* _p, AZUL_KEY _k, KeyEvents _e);
	void Deregister(Inputable* _p, AZUL_KEY _k, KeyEvents _e);
};

#endif _KeyboardEventManager
