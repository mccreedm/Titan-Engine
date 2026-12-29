//IceTerrain
//MM 2026

#ifndef _IceTerrain
#define _IceTerrain

#include "../../../TitanEngine Files/GameObject/GameObject.h"
#include "Terrain.h"

class GraphicsObject_TextureFlat;
class Tank;

class IceTerrain : public Terrain
{
public:
	IceTerrain();
	IceTerrain(const IceTerrain&) = delete; //none for now
	IceTerrain& operator=(const IceTerrain&) = delete;
	~IceTerrain();

	virtual void Draw();
	void Initialize();
	void SceneExit();
	void Collision(Tank*);
private:
};

#endif _IceTerrain