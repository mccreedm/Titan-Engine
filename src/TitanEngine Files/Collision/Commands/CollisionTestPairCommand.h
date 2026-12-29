//CTPC.h
//MM 2026

#ifndef _CollisionTestPairCommand
#define _CollisionTestPairCommand

#include "../../Scene/Commands/CommandBase.h"
#include "../CollidableGroup.h"
#include "../CollisionDispatchBase.h"

#include "CollisionTestCommandBase.h"

class CollisionTestPairCommand : public CollisionTestCommandBase
{
public:
	CollisionTestPairCommand() = delete; //no need

	CollisionTestPairCommand(CollidableGroup* _c1, CollidableGroup* _c2, CollisionDispatchBase* pd);
	CollisionTestPairCommand(const CollisionTestPairCommand&) = delete; //none for now
	CollisionTestPairCommand& operator=(const CollisionTestPairCommand&) = delete;
	~CollisionTestPairCommand();

	virtual void Execute() override;
private:
	CollidableGroup* pG1;
	CollidableGroup* pG2;
	CollisionDispatchBase* pDispatch;
};

#endif _CollisionTestPairCommand
