//BattleFloor
//MM 2026

#ifndef _BattleFloor
#define _BattleFloor

//includes
#include "../../TitanEngine Files/GameObject/GameObject.h"
#include "../../TitanEngine Files/Titan.h"

class GraphicsObject_TextureFlat; //this is what the plane is so let's forward dec it

class BattleFloor : public GameObject
{
public:
	BattleFloor();
	BattleFloor(const BattleFloor&) = delete; //none for now
	BattleFloor& operator=(const BattleFloor&) = delete;
	~BattleFloor();

	//no update needed for this one, it doesn't change
	virtual void Draw();

	virtual void Alarm0();
	//virtual void Alarm1();
	virtual void Alarm2();
	virtual void SceneEntry();

private:
	GraphicsObject_TextureFlat* pGObj_Plane;
};
#endif _BattleFloor