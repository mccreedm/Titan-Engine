//SwapScene.h
//MM 2026

#ifndef _SwapScene
#define _SwapScene

#include "../../TitanEngine Files/Scene/Scene.h"

//inanimate
class Cube;

//animate
class Tank;
class UFO;

class SwapScene : public Scene
{
public:
	SwapScene() = default;
	SwapScene(const SwapScene&) = delete; //none for now
	SwapScene& operator=(const SwapScene&) = delete;
	~SwapScene() = default;

private:
	Tank* pTank = nullptr;
	Cube* pC1 = nullptr;
	Cube* pC2 = nullptr;
	Cube* pC3 = nullptr;
	UFO* pUFO = nullptr;
	virtual void Initialize();
	virtual void SceneEnd();
};


#endif _SwapScene