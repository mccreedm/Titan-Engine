//CTPC.h
//MM 2026

#ifndef _CollisionTestTerrainCommand
#define _CollisionTestTerrainCommand

#include "../../Scene/Commands/CommandBase.h"
#include "../CollidableGroup.h"
#include "../CollisionDispatchBase.h"

#include "CollisionTestCommandBase.h"
class TerrainClass;
class TRAIterator;
class CollisionTestTerrainCommand : public CollisionTestCommandBase
{
public:
	CollisionTestTerrainCommand() = delete; //no need

	CollisionTestTerrainCommand(CollidableGroup* _c1, TerrainClass* _t);
	CollisionTestTerrainCommand(const CollisionTestTerrainCommand&) = delete; //none for now
	CollisionTestTerrainCommand& operator=(const CollisionTestTerrainCommand&) = delete;
	~CollisionTestTerrainCommand();

	virtual void Execute() override;
private:
	CollidableGroup* pG1;
	TerrainClass* pT;
	//TRAIterator* itCell;
};

#endif _CollisionTestTerrainCommand
