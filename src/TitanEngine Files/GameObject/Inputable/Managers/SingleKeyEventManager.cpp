//SingleKeyEventManager.cpp
//MM 2026

#include "SingleKeyEventManager.h"
#include "../Inputable.h"
#include "../InputableAttorney.h"

SingleKeyEventManager::SingleKeyEventManager(AZUL_KEY _k)
	:storedKey(_k)
{
	prevState = KeyEvents::KEY_RELEASE;
}

/// <summary>
/// This one is complex. It first stores the key state and determines if the key is being held or not using that. The held behavior and single clicks have
/// different lists that they are stored in. 
/// </summary>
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

/// <summary>
/// Here, as mentioned previously, we assign the inputable to a list based on the keyEvent behavior.
/// </summary>
void SingleKeyEventManager::Register(Inputable* _i, KeyEvents _e)
{
	switch (_e) //switch statement here because we're going based on key events
	{
	case KeyEvents::KEY_PRESS:
		InputableAttorney::GameLoop::SetStorageLR(keyPressedList.insert(keyPressedList.end(), _i), _i);
		//_i->setStorageLR(keyPressedList.insert(keyPressedList.end(), _i));
		//keyPressedList.push_back(_i);
		break;
	case KeyEvents::KEY_RELEASE:
		InputableAttorney::GameLoop::SetStorageLR(keyReleasedList.insert(keyReleasedList.end(), _i), _i);
		//_i->setStorageLR(keyReleasedList.insert(keyReleasedList.end(), _i));
		//keyReleasedList.push_back(_i);
		break;
	case KeyEvents::KEY_UP:
		InputableAttorney::GameLoop::SetStorageLR(keyUpList.insert(keyPressedList.end(), _i), _i);
		//_i->setStorageLR(keyUpList.insert(keyPressedList.end(), _i));
		//keyPressedList.push_back(_i);
		break;
	case KeyEvents::KEY_DOWN:
		InputableAttorney::GameLoop::SetStorageLR(keyDownList.insert(keyReleasedList.end(), _i), _i);
		//_i->setStorageLR(keyDownList.insert(keyReleasedList.end(), _i));
		//keyReleasedList.push_back(_i);
		break;
	}
}

/// <summary>
/// Here, as mentioned previously, we deregister the inputable from a list based on the keyEvent behavior.
/// </summary>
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