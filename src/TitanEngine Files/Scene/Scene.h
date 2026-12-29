//Scene.h
//MM 2026

#ifndef _Scene
#define _Scene

//includes
#include "../GameObject/Updatable/UpdatableManager.h"
#include "../GameObject/Drawable/DrawableManager.h"
#include "../GameObject/Alarmable/AlarmableManager.h"
#include "../TerrainClass/TerrainClass.h"
#include "../../TitanEngine Files/Asset Managers/Camera/CameraManager.h"
#include "../../TitanEngine Files/Asset Managers/Camera/CamChecker.h"
#include "../../TitanEngine Files/Asset Managers/Camera/GodCamController.h"
#include "../../TitanEngine Files/GameObject/Inputable/Managers/KeyboardEventManager.h"
#include "../Collision/CollisionManager.h"
#include "./Commands/SceneRegistrationBroker.h"
class Scene
{
public:
	Scene();
	Scene(const Scene&) = delete; //none for now
	Scene& operator=(const Scene&) = delete;
	virtual ~Scene();

	CameraManager* getCamManager() const { return cManager; }
	TerrainClass* getTerrain() const { return pTerrain; }

protected:
	CameraManager* cManager;
	TerrainClass* pTerrain = nullptr;

	template <typename C1, typename C2>
	void SetCollisionPair()
	{
		colManager->SetCollisionPair<C1, C2>();
	}

	template <typename C>
	void SetCollisionSelf()
	{
		colManager->SetCollisionSelf<C>();
	}

	template <typename C>
	void SetCollisionTerrain(TerrainClass* _t)
	{
		colManager->SetCollisionTerrain<C>(_t);
	}

private:
	friend class SceneAttorney; //we can just let attorney do the talking

	/// <summary>
	/// user defined - NOT implemented here
	/// </summary>
	//scene start & end
	virtual void Initialize() {};
	virtual void SceneEnd() {};

	//update commands
	void Register(Updatable* _u);
	void Deregister(Updatable* _u);
	void Update();

	//draw commands
	void Register(Drawable* _u);
	void Deregister(Drawable* _u);
	void Draw();

	//alarm commands
	void Register(Alarmable* _a, float _t, AlarmableManager::AlarmNo alarmNo);
	void Deregister(Alarmable* _a, AlarmableManager::AlarmNo alarmNo);

	//keyboard commands
	void Register(Inputable* _i, AZUL_KEY _k, KeyEvents _e);
	void Deregister(Inputable* _i, AZUL_KEY _k, KeyEvents _e);

	//collision commands
	void Register(Collidable* _c);
	void Deregister(Collidable* _c);
	CollisionManager* getColManager() const { return colManager; }

	void SubmitCommand(CommandBase* _c);

	//our personal managers for this scene
	SceneRegistrationBroker* sBroker;
	UpdatableManager* uManager;
	DrawableManager* dManager;
	AlarmableManager* aManager;
	KeyboardEventManager* kManager;
	CollisionManager* colManager;
	CamChecker* cChecker;
	GodCamController* gCamController;
};


#endif _Scene