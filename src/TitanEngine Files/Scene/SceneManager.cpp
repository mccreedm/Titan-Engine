// SceneManager
// mm 2026

#include "SceneManager.h"
#include "Scene.h"
#include "SceneAttorney.h"
#include "SceneNull.h"
#include "SceneChangeNullStrategy.h"
#include "SceneChangeStrategy.h"
#include <iostream>

SceneManager* SceneManager::ptrInstance = nullptr; //important for singletons, initialize to nullptr

SceneManager::SceneManager()
{
	currScene = new SceneNull();
	sceneChangeNull = new SceneChangeNullStrategy();
	activeStrat = sceneChangeNull;
	sceneChangeStrat = new SceneChangeStrategy();
}

void SceneManager::privSetStartScene(Scene* _s)
{
	assert(currScene != nullptr); //double check
	delete currScene;
	currScene = _s;
}

void SceneManager::Draw()
{
	SceneAttorney::GameLoop::Draw(currScene);
	//currScene->Draw();
}

void SceneManager::Update()
{
	activeStrat->Execute();
	SceneAttorney::GameLoop::Update(currScene);
	//currScene->Update();
}

void SceneManager::InitStartScene()
{
	//currScene->Initialize();
	SceneAttorney::GameLoop::Initialize(currScene);
}

/// <summary>
/// Called by user through SetNextScene wrapper.
/// </summary>
/// <param name="_nS"></param>
void SceneManager::privSetNextScene(Scene* _nS)
{
	assert(currScene != _nS); //double check
	activeStrat = sceneChangeStrat; //happens on next frame since execute goes every frame
	sceneChangeStrat->setScene(_nS);
}

/// <summary>
/// Called by user through changeScene wrapper. Kills previous scene before initializing new one.
/// </summary>
/// <param name="_nS"></param>
void SceneManager::privChangeScene(Scene* _nS)
{
	//currScene->SceneEnd();
	SceneAttorney::GameLoop::SceneEnd(currScene);
	delete currScene; //prevent leaks by deleting old scenes the second we stop using them.
	currScene = _nS;
	InitStartScene();
	activeStrat = sceneChangeNull;
}

void SceneManager::Delete()
{
	if (ptrInstance != nullptr)
	{
		if (ptrInstance->currScene != nullptr)
		{
			//ptrInstance->currScene->SceneEnd();
			SceneAttorney::GameLoop::SceneEnd(ptrInstance->currScene);
			delete ptrInstance->currScene;
			ptrInstance->currScene = nullptr;
			delete ptrInstance->sceneChangeNull;
			delete ptrInstance->sceneChangeStrat;
		}
		delete ptrInstance;
		ptrInstance = nullptr;
	}
}
