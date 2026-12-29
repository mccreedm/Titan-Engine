//SceneDemo.h
//MM 2026

#ifndef _SceneDemo
#define _SceneDemo

#include "../../TitanEngine Files/Scene/Scene.h"
class WorldPlane;
class Frigate;	
class House;
class Enemy;

class SceneDemo : public Scene
{
public:
	SceneDemo() = default;
	SceneDemo(const SceneDemo&) = delete; //none for now
	SceneDemo& operator=(const SceneDemo&) = delete;
	~SceneDemo() = default;

private:
	House* pHouse = nullptr;
	Enemy* pE1 = nullptr;
	Enemy* pE2 = nullptr;
	Frigate* pFrigate = nullptr;
	WorldPlane* pPlane = nullptr;
	virtual void Initialize();
	virtual void SceneEnd();
};


#endif _SceneDemo