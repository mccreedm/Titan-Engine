//EnemyManager
//MM 2026

#include "EnemyManager.h"
#include "../../TitanEngine Files/Scene/SceneManager.h"

//scene switch
#include "Level2.h"
#include "WinScreen.h"

void EnemyManager::removeSkull()
{
	skullCount -= 1;
	checkLevelStatus();
	//if (skullCount == 0)
	//{
	//	SceneManager::SetNextScene(new Level2);
	//}
}

void EnemyManager::removeDog()
{
	dogCount -= 1;
	checkLevelStatus();
	//if (skullCount == 0)
	//{
	//	SceneManager::SetNextScene(new Level2);
	//}
}

void EnemyManager::checkLevelStatus()
{
	if (dogCount == 0 && skullCount == 0)
	{
		if (isLevelTwo)
		{
			SceneManager::SetNextScene(new WinScreen());
		}
		else
		{
			SceneManager::SetNextScene(new Level2);
		}
	}
}

