//SkullManager
//MM 2026

#include "SkullManager.h"
#include "../../../TitanEngine Files/Scene/SceneManager.h"

//scene switch
#include "../../Level1/Level2.h"

void SkullManager::removeSkull()
{
	skullCount -= 1;
	checkLevelStatus();
	//if (skullCount == 0)
	//{
	//	SceneManager::SetNextScene(new Level2);
	//}
}

void SkullManager::removeDog()
{
	dogCount -= 1;
	checkLevelStatus();
	//if (skullCount == 0)
	//{
	//	SceneManager::SetNextScene(new Level2);
	//}
}

void SkullManager::checkLevelStatus()
{
	if (dogCount == 0 && skullCount == 0)
	{
		SceneManager::SetNextScene(new Level2);
	}
}

