//Terrain
//MM 2026

#ifndef _Terrain
#define _Terrain

#include "../../../TitanEngine Files/GameObject/GameObject.h"
class GraphicsObject_TextureFlat;

class Terrain : public GameObject
{
public:
	Terrain(const std::string& pText);
	Terrain(const Terrain&) = delete; //none for now
	Terrain& operator=(const Terrain&) = delete;
	~Terrain();

	virtual void Draw();
	virtual void SetPos(const Matrix& _pos);

protected:
	GraphicsObject_TextureFlat* pGObj_Floor;
	Matrix TerrainScale;
	Matrix TerrainRotTrans;
};

#endif _Terrain