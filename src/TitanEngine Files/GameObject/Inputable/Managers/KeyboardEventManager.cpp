//KeyboardEventManager.cpp
//MM 2026

#include "KeyboardEventManager.h"
#include "SingleKeyEventManager.h"
#include "../Inputable.h"
#include "../InputableAttorney.h"

KeyboardEventManager::~KeyboardEventManager()
{
	for (MapKeyManager::iterator it = singleKeyMap.begin(); it != singleKeyMap.end(); it++)
	{
		delete it->second;
	}
	singleKeyMap.clear();
}

/// <summary>
/// processes the events
/// </summary>
void KeyboardEventManager::ProcessKeyEvents()
{
	for (MapKeyManager::iterator it = singleKeyMap.begin(); it != singleKeyMap.end(); it++)
	{
		it->second->ProcessKeyEvent();
	}
}

/// <summary>
/// Second in the map is the SKEM.
/// </summary>
void KeyboardEventManager::Register(Inputable* _i, AZUL_KEY _k, KeyEvents _e)
{
	MapKeyManager::iterator it = singleKeyMap.find(_k);
	if (it != singleKeyMap.end())
	{
		//already exists, update
		it->second->Register(_i, _e);
	}
	else
	{
		//doesn't exist, make new
		SingleKeyEventManager* sPtr = new SingleKeyEventManager(_k);
		sPtr->Register(_i, _e);
		singleKeyMap[_k] = sPtr;
	}
}

/// <summary>
/// Second in the map is the SKEM.
/// </summary>
void KeyboardEventManager::Deregister(Inputable* _i, AZUL_KEY _k, KeyEvents _e)
{
	MapKeyManager::iterator it = singleKeyMap.find(_k);
	if (it != singleKeyMap.end())
	{
		it->second->Deregister(_i, _e);
	}
}