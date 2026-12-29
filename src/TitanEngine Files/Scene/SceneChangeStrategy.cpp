//SCS.cpp
//MM 2026
#include "SceneChangeStrategy.h"
#include "SceneManager.h"

void SceneChangeStrategy::Execute()
{
	SceneManager::changeScene(nextScene);
}