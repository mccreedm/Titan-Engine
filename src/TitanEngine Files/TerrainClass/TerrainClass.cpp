//TerrainClass
//MM 2026

#include "TerrainClass.h"
#include "AzulCore.h"
#include "TextureTGA.h"
#include "GpuVertTypes.h"
#include "../Math/PWMathTools.h"
#include "../Collision/Visualizer/Colors.h"
#include "../Asset Managers/Shaders/ShaderManager.h"
#include "../Asset Managers/Textures/TextureManager.h"
//#include "Model.h"
#include "../../User Code/DemoGame/Tank.h"
#include "../Collision/CollisionVolume/CollisionVolumeAABB.h"

#include "../Scene/Scene.h"
#include "../Scene/SceneManager.h"

#include "Vect.h"

/// <summary>
/// \ingroup Terrain TerrainClass
/// Creates terrain using the following method:<br>
/// (1) Gets the heightmap from file.<br>
/// (2) Asserts that the height and width of the image are equal.<br>
/// (3) Calculates the number of vertices and triangles and createst the respective vertices.<br>
/// (4) Iterates through each terrain index (one loop for i and one for j) and assigns the respective values to them with respects to channel #3.<br>
/// (5) In the same loop, also maps the UV values.<br>
/// (6) Now that the number of cells is known, resizes the cellAABBs vertex.<br>
/// (7) Steps through the same indices BACKWARDS to map the triangles.<br>
/// (8) In the same loop, also creates AABBs for each cell and sets their min/max.<br>
/// (9) Now that the lists of vertices and triangles are complete, creates the model using that data before deleting the triangles list.<br>
/// (10) Creates the barycentric display AABB as well.
/// </summary> 
/// <param name="_heightMap"></param>
/// <param name="sideLen"></param>
/// <param name="_maxHeight"></param>
/// <param name="_yPos"></param>
/// <param name="_texture"></param>
/// <param name="_u"></param>
/// <param name="_v"></param>
TerrainClass::TerrainClass(const std::string& _heightMap, float sideLen, float _maxHeight, float _yPos, const std::string _texture, float _u, float _v)
	:heightMap(_heightMap), sideLength(sideLen), maxHeight(_maxHeight), yPos(_yPos), texture(_texture), u(_u), v(_v), imgHeight(0), imgWidth(0)
{
	int icomp;
	unsigned int dtype;
	std::string path = heightMap;
	const char* hTmp = path.c_str();
	GLbyte* imgData = gltReadTGABits(hTmp, &imgWidth, &imgHeight, &icomp, &dtype);
	assert(imgWidth == imgHeight && imgWidth != 0); //needs to be square

	int NUM_VERTS = imgHeight * imgWidth;
	int NUM_TRIANGLES = (imgWidth - 1) * (imgHeight - 1) * 2;

	pVerts = new VertexStride_VUN[NUM_VERTS];
	TriangleIndex* tList = new TriangleIndex[NUM_TRIANGLES];

	//step 1 - vertices

	//start at bottom row first as per lecture
	for (int j = 0; j < imgHeight; j++) 
	{
		for (int i = 0; i < imgWidth; i++) 
		{
			int vIndex = PWMathTools::getVertexIndex(i, j, imgWidth);
			int pIndex = PWMathTools::getPixelIndex(i, j, imgWidth) * 3; //*3 to go to red channel
			unsigned char h = static_cast<unsigned char>(imgData[pIndex]);
			float height = (float)h / 255.0f * maxHeight; //scaling properly - normalize * maxHeight

			pVerts[vIndex].x = (i * sideLength) / (imgWidth - 1); //x index * sideLength / width index
			pVerts[vIndex].y = height + yPos; //height val + origin
			pVerts[vIndex].z = (j * sideLength) / (imgHeight - 1); //j index * sideLength / height index

			//maps u and v from bottom left corner
			pVerts[vIndex].u = (float)i / (imgWidth - 1);
			pVerts[vIndex].v = 1.0f - (float)j / (imgHeight - 1);
			pVerts[vIndex].txt = 0.0f;

			pVerts[vIndex].nx = 0.0f;
			pVerts[vIndex].ny = 0.0f;
			pVerts[vIndex].nz = 0.0f;

		}
	}

	cellAABBs.resize((imgWidth - 1) * (imgHeight - 1));

	//step 2 - tris
	for (int j = 0; j < imgHeight - 1; j++) //-1 for index of height
	{
		for (int i = 0; i < imgWidth - 1; i++) //-1 for index of width
		{
			unsigned int corner0 = PWMathTools::getVertexIndex(i, j, imgWidth);
			unsigned int corner1 = PWMathTools::getVertexIndex(i + 1, j, imgWidth);
			unsigned int corner2 = PWMathTools::getVertexIndex(i, j + 1, imgWidth);
			unsigned int corner3 = PWMathTools::getVertexIndex(i + 1, j + 1, imgWidth);

			int tIndex = PWMathTools::getTriIndex(i, j, imgWidth);

			tList[tIndex] = { corner0, corner2, corner1 };
			tList[tIndex + 1] = { corner1, corner2, corner3 };

			//calculate min/max right now for functions later

			int cellIndex = PWMathTools::getCellIndex(i, j, imgWidth);

			Vect v0(pVerts[corner0].x, pVerts[corner0].y, pVerts[corner0].z);
			Vect v1(pVerts[corner1].x, pVerts[corner1].y, pVerts[corner1].z);
			Vect v2(pVerts[corner2].x, pVerts[corner2].y, pVerts[corner2].z);
			Vect v3(pVerts[corner3].x, pVerts[corner3].y, pVerts[corner3].z);

			Vect min;
			Vect max;

			min.X() = std::min({ v0.X(), v1.X(), v2.X(), v3.X() });
			min.Y() = std::min({ v0.Y(), v1.Y(), v2.Y(), v3.Y() });
			min.Z() = std::min({ v0.Z(), v1.Z(), v2.Z(), v3.Z() });

			max.X() = std::max({ v0.X(), v1.X(), v2.X(), v3.X() });
			max.Y() = std::max({ v0.Y(), v1.Y(), v2.Y(), v3.Y() });
			max.Z() = std::max({ v0.Z(), v1.Z(), v2.Z(), v3.Z() });

			cellAABBs[cellIndex] = new CollisionVolumeAABB();
			cellAABBs[cellIndex]->setMinMax(min, max);
		}
	}

	//DebugMsg::out("Number of Vertices: %i\n", NUM_VERTS);
	//DebugMsg::out("Number of Triangles: %i\n", NUM_TRIANGLES);

	pModel = new Model(pVerts, NUM_VERTS, tList, NUM_TRIANGLES);

	barycentricDisplay = new CollisionVolumeAABB();

	//delete [] pVerts;
	delete [] tList;

}


/// <summary>
/// \ingroup Terrain TerrainClass
///	Creates the terrain from the model when called by the user. Acts as the "initialize" function to prevent scenes from requiring a terrain unneccesarily.<br>
/// Follows the following process to do so:<br>
/// (1) (OPTIONALLY) Sets the color vector using the Colors class and uses it to create the Graphic Object for the wireframe terrain.<br>
/// (2) Creates the Graphics Object for the regular terrain in correspondence with the Texture Manager.<br>
/// (3) Sets the world matrix of the terrain and submits it for Draw registration, while flagging it as registered.
/// </summary>
void TerrainClass::CreateTerrain()
{
	Vect green = Colors::Green;

	pFrame = new GraphicsObject_WireframeConstantColor(pModel, ShaderManager::getShaderObj("pShaderObject_constantColor"), green);

	//Vect LightColor = Vect(1.50f, 1.50f, 1.50f, 1.0f);
	//Vect LightPos = Vect(1.0f, 1.0f, 1.0f, 0.0f);

	pTerrain = new GraphicsObject_TextureFlat(pModel, ShaderManager::getShaderObj("pShaderObject_texture"), TextureManager::getTexture(texture));
	Matrix world(IDENTITY);
	pTerrain->SetWorld(world);
	SubmitDrawRegistration();
	isRegistered = true;
}

/// <summary>
/// \ingroup Terrain TerrainClass
/// Renders the terrain using the Scene's camera.
/// </summary>
void TerrainClass::Draw()
{
	Camera* pCam3D = SceneManager::getCurrScene()->getCamManager()->getCam();
	//pFrame->Render(pCam3D);
	pTerrain->Render(pCam3D);

	//for (auto& b : cellAABBs)
	//{
	//	b->DebugView(Colors::Red);
	//}
}

/// <summary>
/// \ingroup Terrain TerrainClass
/// Finds the cell below the specified position through the following process:<br>
/// (1) Puts the X and Z values of the specified position into local space using the sidelength and imgWidth/imgHeight.<br>
/// (2) Snaps them to the grid by casting to int.<br>
/// (3) Uses the PWMathTools getCellIndex function to find the index below and return it.<br>
/// (See PWMathTool::getCellIndex documentation for details on how that function works).
/// </summary>
/// <param name="pos"></param>
/// <returns></returns>
int TerrainClass::FindCellBelow(const Vect& pos)
{
	//float first
	float localX = (pos.X() / sideLength) * (imgWidth - 1);
	float localZ = (pos.Z() / sideLength) * (imgHeight - 1);

	//snap to grid (int)
	int i = int(localX);
	int j = int(localZ);

	//Out of Bounds check - return to prevent crash
	//if (i < 0 || j < 0 || i >= imgWidth - 1 || j >= imgHeight - 1)
	//{
	//	return 0;
	//}

	int cellIndex = PWMathTools::getCellIndex(i, j, imgWidth);
	return cellIndex;
}

/// <summary>
/// \ingroup Terrain TerrainClass
/// Finds the cells below the specified BSphere using the following process:<br>
/// (1) Retrieves the center and radius from the BSphere.<br>
/// (2) Finds the minimum/maximum X and Z values using the retrieved data.<br>
/// (3) Calculates the min/max I and J values using side length and imgWidth/imgHeight.<br>
/// (4) Modifies the minI/maxI/minJ/maxJ values directly, as those parameters are references.
/// </summary>
/// <param name="bs"></param>
/// <param name="minI"></param>
/// <param name="maxI"></param>
/// <param name="minJ"></param>
/// <param name="maxJ"></param>
void TerrainClass::FindCellsBelow(const CollisionVolumeBSphere& bs, int& minI, int& maxI, int& minJ, int& maxJ)
{
	//calculate min/max and then show everything in between those indices
	Vect center = bs.getCenter();
	float radius = bs.getRadius();

	float minX = center.X() - radius;
	float minZ = center.Z() - radius;

	float maxX = center.X() + radius;
	float maxZ = center.Z() + radius;

	minI = int((minX / sideLength) * (imgWidth - 1));
	maxI = int((maxX / sideLength) * (imgWidth - 1));
	minJ = int((minZ / sideLength) * (imgHeight - 1));
	maxJ = int((maxZ / sideLength) * (imgHeight - 1));
}

/// <summary>
/// \ingroup Terrain TerrainClass
/// Finds the cells to be used in collision math using the following process:<br>
/// (1) Finds the cells below the provided BSphere using the FindCellsBelow process (see FindCellsBelow documentation for details on that method).<br>
/// (2) Makes sure the cells are within the bounds of the Terrain.<br>
/// (3) Iterates through the i/j values, retrieving each cellIndex and putting them into the return vector.<br>
/// (4) Return the vector of collision cells once the loop is complete.
/// </summary>
/// <param name="bs"></param>
/// <returns></returns>
std::vector<int> TerrainClass::GetCollisionCells(const CollisionVolumeBSphere& bs)
{
	//calculate min/max and then get everything in between those indices
	int minI, maxI, minJ, maxJ;

	FindCellsBelow(bs, minI, maxI, minJ, maxJ);

	//Out of Bounds check - return to prevent crash
	if (minI < 0 || minJ < 0 || maxI >= imgWidth - 1 || maxJ >= imgHeight - 1)
	{
		return {};
	}

	std::vector<int> cellVect;

	for (int j = minJ; j < maxJ; j++)
	{
		for (int i = minI; i < maxI; i++)
		{
			int cellIndex = PWMathTools::getCellIndex(i, j, imgWidth);
			cellVect.push_back(cellIndex);
		}
	}

	return cellVect;
}

/// <summary>
/// \ingroup Terrain TerrainClass
/// Shows the cell below the given position using the following process:<br>
/// (1) Puts the X and Z values of the specified position into local space using the sidelength and imgWidth/imgHeight.<br>
/// (2) Snaps them to the grid by casting to int.<br>
/// (3) Makes sure the cells are within the bounds of the Terrain.<br>
/// (4) Uses the PWMathTools getCellIndex function to find the index below and return it (See PWMathTool::getCellIndex documentation for details on how that function works).<br>
/// (5) Visualizes the cell returned from the above step by accessing it in cellAABBs and calling its DebugView function.
/// </summary>
/// <param name="pos"></param>
void TerrainClass::ShowCellBelow(const Vect& pos)
{
	//float first
	float localX = (pos.X() / sideLength) * (imgWidth - 1);
	float localZ = (pos.Z() / sideLength) * (imgHeight - 1);

	//snap to grid (int)
	int i = int(localX);
	int j = int(localZ);

	//Out of Bounds check - return to prevent crash
	if (i < 0 || j < 0 || i >= imgWidth - 1 || j >= imgHeight - 1)
	{
		return;
	}

	int cellIndex = PWMathTools::getCellIndex(i, j, imgWidth);

	cellAABBs[cellIndex]->DebugView(Colors::White);
}

/// <summary>
/// \ingroup Terrain TerrainClass
/// Shows the cells below the given BSphere using the following process:<br>
/// (1) Finds the cells below the provided BSphere using the FindCellsBelow process (see FindCellsBelow documentation for details on that method).<br>
/// (2) Makes sure the cells are within the bounds of the Terrain.<br>
/// (3) Iterates through the i/j values.<br>
/// (4) Visualizes each cell iterated over in the above step by accessing it in cellAABBs and calling its DebugView function.
/// </summary>
/// <param name="bs"></param>
void TerrainClass::ShowCellsBelow(const CollisionVolumeBSphere& bs)
{
	//calculate min/max and then show everything in between those indices
	int minI, maxI, minJ, maxJ;

	FindCellsBelow(bs, minI, maxI, minJ, maxJ);

	//Out of Bounds check - return to prevent crash
	if (minI < 0 || minJ < 0 || maxI >= imgWidth - 1 || maxJ >= imgHeight - 1)
	{
		return;
	}

	for (int j = minJ; j < maxJ; j++)
	{
		for (int i = minI; i < maxI; i++)
		{
			int cellIndex = PWMathTools::getCellIndex(i, j, imgWidth);
			cellAABBs[cellIndex]->DebugView(Colors::White);
		}
	}
}

void TerrainClass::Intersect(Tank* _t)
{
	int minI, maxI, minJ, maxJ;
	const CollisionVolumeBSphere& b = _t->getBSphere();
	FindCellsBelow(b, minI, maxI, minJ, maxJ);
	//Out of Bounds check - return to prevent crash
	if (minI < 0 || minJ < 0 || maxI >= imgWidth - 1 || maxJ >= imgHeight - 1)
	{
		return;
	}
	
	for (int j = minJ; j < maxJ; j++)
	{
		for (int i = minI; i < maxI; i++)
		{
			int cellIndex = PWMathTools::getCellIndex(i, j, imgWidth);
			const CollisionVolumeAABB& aabbTmp = *cellAABBs[cellIndex];
			if (!PWMathTools::Intersect(aabbTmp, b))
			{
				aabbTmp.DebugView(Colors::Blue);
			}
			else if (PWMathTools::Intersect(aabbTmp, b))
			{
				aabbTmp.DebugView(Colors::Yellow);
				if (PWMathTools::Intersect(aabbTmp, _t->getCollVolume()))
				{
					aabbTmp.DebugView(Colors::Red);
				}
			}
		}
	}
}

/// <summary>
/// \ingroup Terrain TerrainClass
/// Finds the normal under a given point using the barycentric method, done with the following process:<br>
/// (1) Puts the X and Z values of the specified position into local space using the sidelength and imgWidth/imgHeight.<br>
/// (2) Snaps them to the grid by casting to int.<br>
/// (3) Makes sure the cells are within the bounds of the Terrain.<br>
/// (4) Gets the cell bounds using the points and the getCellIndex function (See PWMathTool::getCellIndex documentation for details on how that function works).<br>
/// (5) Creates the cell vertices using the values retrieved from the previous step.<br>
/// (6) Creates the cellX and cellZ floats, and using them, creates the upper and lower triangles using the cell vertices.<br>
/// (7) Creates the position vector using the position's X and Z values, disregarding Y.<br>
/// (8) Calculates the edges and P - A values.<br>
/// (9) Calculates the lengths squared of the edges and the dot products of the edges as well as the edges with P-A.<br>
/// (10) Using the lengths squared of the edges and the values of the edges themselves, calculates S^2<br>.
/// (11) Makes sure that the value of S^2 is not trivially close to zero.<br>
/// (12) Calculates the beta, gamma, and remnant values.<br>
/// (13) Using the values calculated in the previous step along with the cell vertex values, calculate the Y position.<br>
/// (14) Calculates the position of the specified triangle (top or bottom).<br>
/// (15) Calculate the min/max positions of the AABB.<br>
/// (16) Visualizes the AABB by accessing it in cellAABBs and calling its DebugView function.
/// (17) Returns the Y position.<br> 
/// </summary>
/// <param name="pos"></param>
/// <returns></returns>
float TerrainClass::getTerrainPos(const Vect& pos)
{

	//float first
	float localX = (pos.X() / sideLength) * (imgWidth - 1);
	float localZ = (pos.Z() / sideLength) * (imgHeight - 1);

	//snap to grid (int)
	int i = int(localX);
	int j = int(localZ);

	//Out of Bounds check - return to prevent crash
	if (i < 0 || j < 0 || i >= imgWidth - 1 || j >= imgHeight - 1)
	{
		return 0.0f;
	}

	//get the cell bounds like earlier using the 4 corners
	int i0 = PWMathTools::getCellIndex(i, j, imgWidth);
	int i1 = PWMathTools::getCellIndex(i + 1, j, imgWidth);
	int i2 = PWMathTools::getCellIndex(i, j + 1, imgWidth);
	int i3 = PWMathTools::getCellIndex(i + 1, j + 1, imgWidth);

	//cell vertices
	Vect A(pVerts[i0].x, pVerts[i0].y, pVerts[i0].z);
	Vect B(pVerts[i1].x, pVerts[i1].y, pVerts[i1].z);
	Vect C(pVerts[i2].x, pVerts[i2].y, pVerts[i2].z);
	Vect D(pVerts[i3].x, pVerts[i3].y, pVerts[i3].z);

	//get cellX and cellZ vals
	float cellX = localX - i;
	float cellZ = localZ - j;

	Vect v0, v1, v2;

	//upper triangle
	if (cellZ > cellX)
	{
		v0 = A;
		v1 = C;
		v2 = D;
	}
	else
	{
		//lower tri
		v0 = A;
		v1 = D;
		v2 = B;
	}

	//Pos vect - height irrelevant
	Vect P(pos.X(), 0.0f, pos.Z());

	//edges
	Vect e0 = v1 - v0;
	Vect e1 = v2 - v0;
	
	//P - A
	Vect pa = P - v0;

	//len^2 of e0 and e1
	float lenSq0 = e0.dot(e0);
	float lenSq1 = e1.dot(e1);

	//e0e1 alignment
	float e0e1 = e0.dot(e1);
	float pE0 = pa.dot(e0);
	float pE1 = pa.dot(e1);

	//S^2
	float den = lenSq0 * lenSq1 - e0e1 * e0e1;
	
	//prevent /0
	if (fabs(den) < FLT_EPSILON)
	{
		return v0.Y();
	}

	//Beta = (P - A)(B - A) / S^2
	float beta = (lenSq1 * pE0 - e0e1 * pE1) / den;

	//Gamma = (P - A)(C - B) / s2
	float gamma = (lenSq0 * pE1 - e0e1 * pE0) / den;

	//remnant
	float opp = 1.0f - beta - gamma;

	float posY = opp * v0.Y() + beta * v1.Y() + gamma * v2.Y();

	Vect tPos(pos.X(), posY, pos.Z());

	float len = 0.5f;
	Vect dPosMin = tPos - Vect(len, len, len);
	Vect dPosMax = tPos + Vect(len, len, len);
	barycentricDisplay->setMinMax(dPosMin, dPosMax);
	barycentricDisplay->DebugView(Colors::Green);

	return posY;
}

/// <summary>
/// \ingroup Terrain TerrainClass
/// Deletes the TerrainClass using the following process:<br>
/// (1) If it is registered, deletes the terrain and wireframe (if applicable).<br>
/// (2) Deletes the model and barycentric display.<br>
/// (3) Iterates through the list of cellAABBs and deletes each of them.<br>
/// (4) Finally, deletes the list of vertices.<br>
/// (Please note that the triangle list was not needed past original terrain calculation, so it is ALREADY DELETED in the constructor!)
/// </summary>
TerrainClass::~TerrainClass()
{
	//SubmitDrawDeregistration();
	if (isRegistered)
	{
		delete pFrame;
		delete pTerrain;
	}
	delete pModel;
	delete barycentricDisplay;
	for (auto& b : cellAABBs)
	{
		delete b;
	}
	delete[] pVerts;
	//delete[] tList;
}
