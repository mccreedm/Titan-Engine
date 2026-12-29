//CDC.h
//MM 2026

#ifndef _CollisionDeregistrationCommand
#define _CollisionDeregistrationCommand

#include "../../Scene/Commands/CommandBase.h"
#include "../Collidable.h"

class Collidable;
class CollisionDeregistrationCommand : public CommandBase
{
public:
	CollisionDeregistrationCommand() = delete; //no need

	CollisionDeregistrationCommand(Collidable* _c);
	CollisionDeregistrationCommand(const CollisionDeregistrationCommand&) = delete; //none for now
	CollisionDeregistrationCommand& operator=(const CollisionDeregistrationCommand&) = delete;
	~CollisionDeregistrationCommand() = default;

	virtual void Execute() override;
private:
	Collidable* pCol;
};

#endif _CollisionDeregistrationCommand
