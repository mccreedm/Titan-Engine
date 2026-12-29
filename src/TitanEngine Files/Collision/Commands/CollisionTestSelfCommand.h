//CTSC.h
//MM 2026

#ifndef _CollisionTestSelfCommand
#define _CollisionTestSelfCommand

#include "../../Scene/Commands/CommandBase.h"
#include "../CollidableGroup.h"
#include "../CollisionDispatchBase.h"

#include "CollisionTestCommandBase.h"

class CollisionTestSelfCommand : public CollisionTestCommandBase
{
public:
	CollisionTestSelfCommand() = delete; //no need

	CollisionTestSelfCommand(CollidableGroup* _c1, CollisionDispatchBase* pd);
	CollisionTestSelfCommand(const CollisionTestSelfCommand&) = delete; //none for now
	CollisionTestSelfCommand& operator=(const CollisionTestSelfCommand&) = delete;
	~CollisionTestSelfCommand();

	virtual void Execute() override;
private:
	CollidableGroup* pG;
	CollisionDispatchBase* pDispatch;
};

#endif _CollisionTestSelfCommand
