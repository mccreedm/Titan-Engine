//CTPC.cpp
//MM 2026
#include "CollisionTestTerrainCommand.h"
#include "../CollisionVolume/CollisionVolume.h"
#include "../../Math/PWMathTools.h"
#include "../Collidable.h"
#include "../../TerrainClass/TerrainClass.h"
#include "../Visualizer/Colors.h"
#include "../../TerrainClass/RectArea/TerrainRectangleArea.h"
#include "../../TerrainClass/RectArea/TRAIterator.h"

/// <summary>
/// \ingroup CollisionTestTerrainCommand CollisionCommands Collision
/// Assigns the group to its local variable, as well as the Terrain.
/// </summary>
/// <param name="_c1"></param>
/// <param name="_t"></param>
CollisionTestTerrainCommand::CollisionTestTerrainCommand(CollidableGroup* _c1, TerrainClass* _t)
	:pG1(_c1), pT(_t)
{
}

/// <summary>
/// \ingroup CollisionTestTerrainCommand CollisionCommands Collision
/// Nothing is deleted here.
/// </summary>
CollisionTestTerrainCommand::~CollisionTestTerrainCommand()
{
}

/// <summary>
/// \ingroup CollisionTestSelfCommand CollisionCommands Collision
/// Executes the Collision Test Terrain Command with the following process:<br>
/// (1) If either the collection is null/empty or the terrain is invalid, end immediately.<br>
/// (2) Retrieves the ColliderCollection from the group.<br> 
/// (3) For each Collidable in the group, retrieves the BSphere and finds the relevant cells below using it.<br>
/// (4) Creates the TerrainRectangleArea and TerrainIterator using the cells retrieved.<br>
/// (5) If the TRA is valid, begins iterating through the cells and doing the following:<br>
/// (6) Retrieves the CollisionVolumeAABB from each cell.<br>
/// (7) Test #1: Cell AABB vs. Collidable Bounding Sphere. If this test passes, moves onto the following:<br>
/// (8) Test #2: Cell AABB vs. Collidable Collision Volume.<br>
/// (9) If Test #2 passes, execute the Collidable's CollisionTerrain command.<br>
/// (10) Additionally, break out of the cell iteration loop immediately.
/// </summary>
void CollisionTestTerrainCommand::Execute()
{
	//just in case, kill early if null
	if (!pG1 || !pT) return;

	const auto& g1Collection = pG1->getColliderCollection();

	for (Collidable* c : g1Collection)
	{
		const CollisionVolumeBSphere& bs = c->getBSphere();

		int minI, maxI, minJ, maxJ;
		pT->FindCellsBelow(bs, minI, maxI, minJ, maxJ);

		TerrainRectangleArea cells(pT, minI, maxI, minJ, maxJ, pT->getImgWidth());

		if (!cells.empty())
		{
			TRAIterator itCell = cells.begin();
			while (itCell != cells.end())
			{
				const CollisionVolumeAABB& aabbTmp = *itCell;

				//tier 1: AABB vs BS
				if (!PWMathTools::Intersect(aabbTmp, bs))
				{
					aabbTmp.DebugView(Colors::Blue);
				}
				else
				{
					aabbTmp.DebugView(Colors::Yellow);
					if (PWMathTools::Intersect(aabbTmp, c->getCollVolume()))
					{
						aabbTmp.DebugView(Colors::Red);
						c->CollisionTerrain();
						break;
					}
				}
				++itCell;
			}
		}
	}
}


