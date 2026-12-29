//CTPC.cpp
//MM 2026
#include "CollisionTestPairCommand.h"
#include "../CollisionVolume/CollisionVolume.h"
#include "../../Math/PWMathTools.h"
#include "../Collidable.h"

/// <summary>
/// \ingroup CollisionTestPairCommand CollisionCommands Collision
/// Assigns the groups to their local variable, as well as the dispatch.
/// </summary>
/// <param name="_c1"></param>
/// <param name="_c2"></param>
/// <param name="pd"></param>
CollisionTestPairCommand::CollisionTestPairCommand(CollidableGroup* _c1, CollidableGroup* _c2, CollisionDispatchBase* pd)
	:pG1(_c1), pG2(_c2), pDispatch(pd)
{
}

/// <summary>
/// \ingroup CollisionTestPairCommand CollisionCommands Collision
/// Simply deletes pDispatch.
/// </summary>
CollisionTestPairCommand::~CollisionTestPairCommand()
{
	delete pDispatch;
}

/// <summary>
/// \ingroup CollisionTestPairCommand CollisionCommands Collision
/// Executes the Collision Test Pair Command with the following process:<br>
/// (1) If either collection is null/empty, end immediately.<br>
/// (2) Test #1: Group 1 AABB vs. Group 2 AABB - return immediately if nothing intersects.<br>
/// (3) Retrieve the Collider collections as const references.
/// (4) For each Collidable in Collection 1, perform Test #2: Collidable BSphere vs. Group AABB.<br>
/// (5) For Collidables that pass Test #2, test against each Collidable in Collection 2 using the following:<br>
/// (6) Test #3: Collidable 1 BSphere vs. Collidable 2 BSphere.<br>
/// (7) Test #4: Collidable 1 Volume vs. Collidable 2 Volume.<br>
/// (8) If at this point all tests have passed, execute Collision Callbacks for C1 and C2.
/// </summary>
void CollisionTestPairCommand::Execute()
{
	//just in case, kill early if null
	if (!pG1 || !pG2) return;

	//test #1: group 1 AABB vs group 2 AABB - if this doesn't hit, NOTHING does, so just return
	if (!PWMathTools::Intersect(pG1->getAABB(), pG2->getAABB()))
	{
		return;
	}

	const auto& g1Collection = pG1->getColliderCollection();
	const auto& g2Collection = pG2->getColliderCollection();

	for (Collidable* c1 : g1Collection)
	{
		//test 2: each Collidable in g1 vs g2 AABB

		//if there's no collision, move on to next c1
		if (PWMathTools::Intersect(c1->getBSphere(), pG2->getAABB()))
		{
			for (Collidable* c2 : g2Collection)
			{
				//MERGED
				//test 3: c1 BSphere vs c2 BSphere
				//test 4: c1 volume vs c2 volume
				if (PWMathTools::Intersect(c1->getBSphere(), c2->getBSphere()) &&
					PWMathTools::Intersect(c1->getCollVolume(), c2->getCollVolume()))
				{
					pDispatch->ProcessCallbacks(c1, c2);
				}
			}
		}
	}
}