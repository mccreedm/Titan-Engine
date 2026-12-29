//CTCB.h
//MM 2026

#ifndef _CollisionTestCommandBase
#define _CollisionTestCommandBase

class CollisionTestCommandBase
{
public:
	CollisionTestCommandBase() = default;
	CollisionTestCommandBase(const CollisionTestCommandBase&) = delete; //none for now
	CollisionTestCommandBase& operator=(const CollisionTestCommandBase&) = delete;
	virtual ~CollisionTestCommandBase() = default;

	virtual void Execute() = 0; //pure virtual
};

#endif _CollisionTestCommandBase
