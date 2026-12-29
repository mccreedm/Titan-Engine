//Scene.cpp
//MM 2026

#include "Scene.h"

Scene::Scene()
{
	uManager = new UpdatableManager();
	dManager = new DrawableManager();
	aManager = new AlarmableManager();
	sBroker = new SceneRegistrationBroker();
	cManager = new CameraManager();
	kManager = new KeyboardEventManager();
	colManager = new CollisionManager();
	//cChecker = new CamChecker();
	//gCamController = new GodCamController();
}

Scene::~Scene()
{
	delete uManager;
	delete dManager;
	delete aManager;
	delete kManager;
	delete sBroker;
	delete cManager;
	delete colManager;
	//delete cChecker;
	//delete gCamController;
}

/// <summary>
/// Private, engine only. Registers the updatable.
/// </summary>
/// <param name="_u"></param>
void Scene::Register(Updatable* _u)
{
	uManager->Register(_u);
}

/// <summary>
/// Private, engine only. Registers the drawable.
/// </summary>
/// <param name="_u"></param>
void Scene::Register(Drawable* _u)
{
	dManager->Register(_u);
}

/// <summary>
/// Private, engine only. Registers the alarmable.
/// </summary>
/// <param name="_u"></param>
void Scene::Register(Alarmable* _a, float _t, AlarmableManager::AlarmNo alarmNo)
{
	aManager->Register(_t, _a, alarmNo);
}

/// <summary>
/// Private, engine only. Deregisters the updatable.
/// </summary>
/// <param name="_u"></param>
void Scene::Deregister(Updatable* _u)
{
	uManager->Deregister(_u);
}

/// <summary>
/// Private, engine only. Deregisters the drawable.
/// </summary>
/// <param name="_u"></param>
void Scene::Deregister(Drawable* _u)
{
	dManager->Deregister(_u);
}

/// <summary>
/// Private, engine only. Deregisters the alarmable.
/// </summary>
/// <param name="_u"></param>
void Scene::Deregister(Alarmable* _a, AlarmableManager::AlarmNo alarmNo)
{
	aManager->Deregister(_a, alarmNo);
}

/// <summary>
/// Private, engine only. Registers the inputable to the key.
/// </summary>
/// <param name="_u"></param>
void Scene::Register(Inputable* _i, AZUL_KEY _k, KeyEvents _e)
{
	kManager->Register(_i, _k, _e);
}

/// <summary>
/// Private, engine only. Deregisters the inputable.
/// </summary>
/// <param name="_u"></param>
void Scene::Deregister(Inputable* _i, AZUL_KEY _k, KeyEvents _e)
{
	kManager->Deregister(_i, _k, _e);
}

/// <summary>
/// Updates all Scene-level managers.
/// </summary>
void Scene::Update()
{
	sBroker->executeCommands(); //command broker first
	kManager->ProcessKeyEvents(); //then input
	uManager->ProcessElements(); //update all
	colManager->ProcessCollisions(); //collision detection **AFTER** movement
	aManager->ProcessAlarms();
	//gCamController->Update();
}

/// <summary>
/// Only canns ProcessElements once - DrawManager splits and handles the call to Draw2D.
/// </summary>
void Scene::Draw()
{
	dManager->ProcessElements();
	//dManager->Process2DElements();
}

void Scene::SubmitCommand(CommandBase* _c)
{
	sBroker->addCommand(_c);
}
