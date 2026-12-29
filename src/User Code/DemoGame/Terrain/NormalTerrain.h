//NormalTerrain
//MM 2026

#ifndef _NormalTerrain
#define _NormalTerrain

#include "../../../TitanEngine Files/GameObject/GameObject.h"
#include "Terrain.h"

class GraphicsObject_TextureFlat;
class Tank;

class NormalTerrain : public Terrain
{
public:
	NormalTerrain();
	NormalTerrain(const NormalTerrain&) = delete; //none for now
	NormalTerrain& operator=(const NormalTerrain&) = delete;
	~NormalTerrain();

	virtual void Draw();
	void Initialize();
	void SceneExit();
	void Collision(Tank*);
private:
};

#endif _NormalTerrain