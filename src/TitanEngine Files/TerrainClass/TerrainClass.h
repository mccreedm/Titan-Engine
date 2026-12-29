//TerrainClass
//MM 2026

#ifndef _TerrainClass
#define _TerrainClass

#include "../GameObject/Drawable/Drawable.h"
#include "GpuVertTypes.h"
#include "AzulCore.h"
#include <vector>

class Model;
class GraphicsObject_WireframeConstantColor;
class GraphicsObject_TextureFlat;
class CollisionVolumeAABB;
class CollisionVolumeBSphere;
class Tank;
class TerrainClass : public Drawable
{
public:
	TerrainClass(const std::string& _heightMap, float sideLen, float _maxHeight, float _yPos, const std::string _texture, float _u, float _v);
	TerrainClass(const TerrainClass&) = delete; //none for now
	TerrainClass& operator=(const TerrainClass&) = delete;
	virtual ~TerrainClass();

	void Draw();
	void CreateTerrain();

	//helpers
	int FindCellBelow(const Vect& pos);
	void FindCellsBelow(const CollisionVolumeBSphere& bs, int& minI, int& maxI, int& minJ, int& maxJ);
	std::vector<int> GetCollisionCells(const CollisionVolumeBSphere& bs);
	const CollisionVolumeAABB& getCellAABB(int cellIndex) { return *cellAABBs[cellIndex]; }
	int getImgWidth() const { return imgWidth; }
	bool isTerrainRegistered() const { return isRegistered; }

	//Task 1
	void ShowCellBelow(const Vect& pos);
	//Task 2
	void ShowCellsBelow(const CollisionVolumeBSphere& bs);
	//Task 3
	void Intersect(Tank* _t);
	//Task 4
	float getTerrainPos(const Vect& pos);

private:
	std::string heightMap;
	std::string texture;

	float sideLength;
	float maxHeight;
	float yPos;
	float u;
	float v;

	//for helpers
	int imgHeight;
	int imgWidth;

	//for registration
	bool isRegistered = false;

	Model* pModel;
	GraphicsObject_WireframeConstantColor* pFrame;
	GraphicsObject_TextureFlat* pTerrain;
	VertexStride_VUN* pVerts;

	std::vector<CollisionVolumeAABB*> cellAABBs;

	CollisionVolumeAABB* barycentricDisplay;
};


#endif _TerrainClass
