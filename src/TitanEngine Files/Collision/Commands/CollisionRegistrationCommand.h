//CRC.h
//MM 2026

#ifndef _CollisionRegistrationCommand
#define _CollisionRegistrationCommand

#include "../../Scene/Commands/CommandBase.h"
#include "../Collidable.h"

class Collidable;
class CollisionRegistrationCommand : public CommandBase
{
public:
	CollisionRegistrationCommand() = delete; //no need

	CollisionRegistrationCommand(Collidable* _c);
	CollisionRegistrationCommand(const CollisionRegistrationCommand&) = delete; //none for now
	CollisionRegistrationCommand& operator=(const CollisionRegistrationCommand&) = delete;
	~CollisionRegistrationCommand() = default;

	virtual void Execute() override;
private:
	Collidable* pCol;
};

#endif _CollisionRegistrationCommand
