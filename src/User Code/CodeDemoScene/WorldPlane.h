//WorldPlane
//MM 2026

#ifndef _WorldPlane
#define _WorldPlane

//includes
#include "../../TitanEngine Files/GameObject/GameObject.h"
#include "../../TitanEngine Files/Titan.h"

class GraphicsObject_TextureFlat; //this is what the plane is so let's forward dec it
class GraphicsObject_ColorNoTexture;  //this is what the axis is so let's forward dec it

class WorldPlane : public GameObject
{
public:
	WorldPlane();
	WorldPlane(const WorldPlane&) = delete; //none for now
	WorldPlane& operator=(const WorldPlane&) = delete;
	~WorldPlane();

	//no update needed for this one, it doesn't change
	virtual void Draw();

	virtual void Alarm0();
	//virtual void Alarm1();
	virtual void Alarm2();
	virtual void SceneEntry();

private:
	GraphicsObject_TextureFlat* pGObj_Plane;
	GraphicsObject_ColorNoTexture* pGObj_Axis;
};
#endif _WorldPlane