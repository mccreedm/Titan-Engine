//CTSC.cpp
//MM 2026
#include "CollisionTestSelfCommand.h"
#include "../CollisionVolume/CollisionVolume.h"
#include "../../Math/PWMathTools.h"
#include "../Collidable.h"

/// <summary>
/// \ingroup CollisionTestSelfCommand CollisionCommands Collision
/// Assigns the group to its local variable, as well as the dispatch.
/// </summary>
/// <param name="_c1"></param>
/// <param name="pd"></param>
CollisionTestSelfCommand::CollisionTestSelfCommand(CollidableGroup* _c1, CollisionDispatchBase* pd)
	:pG(_c1), pDispatch(pd)
{
}

/// <summary>
/// \ingroup CollisionTestSelfCommand CollisionCommands Collision
/// Deletes pDispatch.
/// </summary>
CollisionTestSelfCommand::~CollisionTestSelfCommand()
{
	delete pDispatch;
}

/// <summary>
/// \ingroup CollisionTestSelfCommand CollisionCommands Collision
/// Executes the Collision Test Self Command with the following process:<br>
/// (1) Retrieves the ColliderCollection from the group.<br>
/// (2) Starting at the beginning of the collection, get the BSphere from the first Collidable.<br>
/// (3) Do the same for the second Collidable in the Collection.<br>
/// (4) Test #1: Collidable 1 BSphere vs. Collidable 2 BSphere.<br>
/// (5) Test #2: Collidable 1 Volume vs. Collidable 2 Volume.<br>
/// (6) Both of the above tests are executed simulataneously - if they both pass, executes collision callbacks for C1 and C2.
/// </summary>
void CollisionTestSelfCommand::Execute()
{
	const CollidableGroup::CollidableCollection& col = pG->getColliderCollection();

	for (auto it1 = col.begin(); it1 != col.end(); it1++)
	{
		Collidable* c1 = *it1; //stored for test 2 later

		const CollisionVolume& bs1 = (*it1)->getBSphere();

		auto it2 = it1; //same type of GO
		it2++; //have t start ONE AFTER it1 or else we're just looking at the same collidable the whole time, nothing happening

		for (it2; it2 != col.end(); it2++)
		{
			Collidable* c2 = *it2; //stored for test 2 later
			const CollisionVolume& bs2 = (*it2)->getBSphere();

			//NEW: Merged to remove continue
			//test 1: c1 BSphere vs c1 BSphere
			//if no collision, move on to next c2
			//test 2: c1 volume vs c2 volume
			if (PWMathTools::Intersect(bs1, bs2) &&
				PWMathTools::Intersect(c1->getCollVolume(), c2->getCollVolume()))
			{
				pDispatch->ProcessCallbacks(c1, c2);
			}
		}
	}
}

//void CollisionTestSelfCommand::Execute()
//{
//	const CollidableGroup::CollidableCollection& col = pG->getColliderCollection();
//
//	for (auto it1 = col.begin(); it1 != col.end(); it1++)
//	{
//		auto it2 = it1; //same type of GO
//		it2++; //have t start ONE AFTER it1 or else we're just looking at the same collidable the whole time, nothing happening
//		const CollisionVolume& bs1 = (*it1)->getCollVolume();
//		for (it2; it2 != col.end(); it2++)
//		{
//			const CollisionVolume& bs2 = (*it2)->getCollVolume();
//			if (PWMathTools::Intersect(bs1, bs2))
//			{
//				pDispatch->ProcessCallbacks(*it1, *it2);
//			}
//		}
//	}
//}