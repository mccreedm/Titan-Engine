//LavaTerrain
//MM 2026

#ifndef _LavaTerrain
#define _LavaTerrain

#include "../../../TitanEngine Files/GameObject/GameObject.h"
#include "Terrain.h"

class GraphicsObject_TextureFlat;
class Tank;

class LavaTerrain : public Terrain
{
public:
	LavaTerrain();
	LavaTerrain(const LavaTerrain&) = delete; //none for now
	LavaTerrain& operator=(const LavaTerrain&) = delete;
	~LavaTerrain();

	virtual void Draw();
	void Initialize();
	void SceneExit();
	void Collision(Tank*);
private:
};

#endif _LavaTerrain