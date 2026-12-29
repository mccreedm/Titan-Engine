//GrassTerrain
//MM 2026

#ifndef _GrassTerrain
#define _GrassTerrain

#include "../../../TitanEngine Files/GameObject/GameObject.h"
#include "Terrain.h"

class GraphicsObject_TextureFlat;
class Tank;

class GrassTerrain : public Terrain
{
public:
	GrassTerrain();
	GrassTerrain(const GrassTerrain&) = delete; //none for now
	GrassTerrain& operator=(const GrassTerrain&) = delete;
	~GrassTerrain();

	virtual void Draw();
	void Initialize();
	void SceneExit();
	void Collision(Tank*);

private:
};

#endif _GrassTerrain