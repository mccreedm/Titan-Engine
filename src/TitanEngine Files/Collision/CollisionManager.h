//CollisionManager.h
//MM 2026

#ifndef _CollisionManager
#define _CollisionManager

#include <vector>
#include "CollidableGroup.h"
#include "CollisionDispatch.h"

#include "Commands/CollisionTestCommandBase.h"
#include "Commands/CollisionTestPairCommand.h"
#include "Commands/CollisionTestSelfCommand.h"
#include "Commands/CollisionTestTerrainCommand.h"
#include "../TerrainClass/TerrainClass.h"


class CollidableGroup;
class CollisionManager
{
public:

	CollisionManager();
	CollisionManager(const CollisionManager&) = delete; // don't need an copy constructor for this one
	CollisionManager& operator=(const CollisionManager&) = delete; // don't need an assignment either
	virtual ~CollisionManager();

	using PWTypeID = int;
	static const PWTypeID PWID_UNDEFINED = -1;

	CollidableGroup* getColGroup(PWTypeID _id);
	void ProcessCollisions();

private:

	using CollGroupCollection = std::vector<CollidableGroup*>;
	CollGroupCollection colGroupCollection;
	
	using CollisionTestCommands = std::vector<CollisionTestCommandBase*>;
	CollisionTestCommands colTestCommands;

	static PWTypeID TypeIDNextNumber;

	const int MAX_COLLISION_GROUP = 32; //32 for demo purposes

	void setGroupForTypeID(PWTypeID _id);
public:
	template <typename C>
	PWTypeID GetTypeID()
	{
		static PWTypeID myTypeID = TypeIDNextNumber++;
		setGroupForTypeID(myTypeID);
		//DebugMsg::out("TypeID Registered: %i\n", myTypeID);
		return myTypeID;
	}

	template <typename C1, typename C2>
	void SetCollisionPair()
	{
		CollidableGroup* pg1 = colGroupCollection[GetTypeID<C1>()];
		CollidableGroup* pg2 = colGroupCollection[GetTypeID<C2>()];
		CollisionDispatch<C1, C2>* pDispatch = new CollisionDispatch<C1, C2>();
		colTestCommands.push_back(new CollisionTestPairCommand(pg1, pg2, pDispatch));
	}

	template <typename C>
	void SetCollisionSelf()
	{
		CollidableGroup* pg = colGroupCollection[GetTypeID<C>()];
		CollisionDispatch<C, C>* pDispatch = new CollisionDispatch<C, C>();
		colTestCommands.push_back(new CollisionTestSelfCommand(pg, pDispatch));
	}

	template <typename C>
	void SetCollisionTerrain(TerrainClass* _t)
	{
		CollidableGroup* pg = colGroupCollection[GetTypeID<C>()];
		colTestCommands.push_back(new CollisionTestTerrainCommand(pg, _t));
	}
};

#endif _CollisionManager
