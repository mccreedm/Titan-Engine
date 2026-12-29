//SceneSwitch.h
//MM 2026

#ifndef _SceneSwitch
#define _SceneSwitch

#include "../../TitanEngine Files/Scene/Scene.h"
class WorldPlane;
class Frigate;
class House;
class Enemy;

class SceneSwitch : public Scene
{
public:
	SceneSwitch() = default;
	SceneSwitch(const SceneSwitch&) = delete; //none for now
	SceneSwitch& operator=(const SceneSwitch&) = delete;
	~SceneSwitch() = default;

private:
	House* pHouse = nullptr;
	Enemy* pE1 = nullptr;
	Enemy* pE2 = nullptr;
	Frigate* pFrigate = nullptr;
	virtual void Initialize();
	virtual void SceneEnd();
};


#endif _SceneSwitch