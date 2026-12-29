//SingleKeyEventManager.cpp
//MM 2026

#include "SingleKeyEventManager.h"
#include "Inputable.h"
#include "InputableAttorney.h"

SingleKeyEventManager::SingleKeyEventManager(AZUL_KEY _k)
	:storedKey(_k)
{
	prevState = KeyEvents::KEY_RELEASE;
}

void SingleKeyEventManager::ProcessKeyEvent()
{
	bool isPressed = Keyboard::GetKeyState(storedKey);
	if (!isPressed)
	{
		if (prevState == KeyEvents::KEY_PRESS)
		{
			prevState = KeyEvents::KEY_RELEASE;
			for (Inputable* i : keyReleasedList)
			{
				InputableAttorney::GameLoop::KeyReleased(i, storedKey);
			}
		}
		else if (prevState == KeyEvents::KEY_PRESS || prevState == KeyEvents::KEY_DOWN)
		{
			prevState = KeyEvents::KEY_UP; //key is up now, trigger uplist
			for (Inputable* i : keyUpList)
			{
				InputableAttorney::GameLoop::KeyUp(i, storedKey);
			}
		}
	}
	else
	{
		if (prevState == KeyEvents::KEY_RELEASE || prevState == KeyEvents::KEY_UP)
		{
			prevState = KeyEvents::KEY_DOWN;
			for (Inputable* i : keyDownList) //key is down now, trigger uplist
			{
				InputableAttorney::GameLoop::KeyDown(i, storedKey);
			}
		}
		else
		{
			prevState = KeyEvents::KEY_PRESS;
			for (Inputable* i : keyPressedList)
			{
				InputableAttorney::GameLoop::KeyPressed(i, storedKey);
			}
		}
	}
}

void SingleKeyEventManager::Register(Inputable* _i, KeyEvents _e)
{
	switch (_e) //switch statement here because we're going based on key events
	{
	case KeyEvents::KEY_PRESS:
		_i->setStorageLR(keyPressedList.insert(keyPressedList.end(), _i));
		//keyPressedList.push_back(_i);
		break;
	case KeyEvents::KEY_RELEASE:
		_i->setStorageLR(keyReleasedList.insert(keyReleasedList.end(), _i));
		//keyReleasedList.push_back(_i);
		break;
	case KeyEvents::KEY_UP:
		_i->setStorageLR(keyUpList.insert(keyPressedList.end(), _i));
		//keyPressedList.push_back(_i);
		break;
	case KeyEvents::KEY_DOWN:
		_i->setStorageLR(keyDownList.insert(keyReleasedList.end(), _i));
		//keyReleasedList.push_back(_i);
		break;
	}
}

void SingleKeyEventManager::Deregister(Inputable* _i, KeyEvents _e)
{
	switch (_e) //switch statement here because we're going based on key events
	{
	case KeyEvents::KEY_PRESS:
		keyPressedList.erase(_i->getStorageLR());
		break;
	case KeyEvents::KEY_RELEASE:
		keyReleasedList.erase(_i->getStorageLR());
		break;
	case KeyEvents::KEY_DOWN:
		keyDownList.erase(_i->getStorageLR());
		break;
	case KeyEvents::KEY_UP:
		keyUpList.erase(_i->getStorageLR());
		break;
	}
}