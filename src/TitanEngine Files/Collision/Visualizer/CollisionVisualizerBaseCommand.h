//CVBC.h
//MM 2026

#ifndef _CollisionVisualizerBaseCommand
#define _CollisionVisualizerBaseCommand

//we need a base class for the future - different visualizer tests

#include "VisualizerPool.h"

class CollisionVisualizerBaseCommand
{
public:
	CollisionVisualizerBaseCommand() = default;
	CollisionVisualizerBaseCommand(const CollisionVisualizerBaseCommand&) = delete; //none for now
	CollisionVisualizerBaseCommand& operator=(const CollisionVisualizerBaseCommand&) = delete;
	virtual ~CollisionVisualizerBaseCommand() = default;

	virtual void Execute() = 0; //pure virtual
	virtual void Recycle(VisualizerPool* p) = 0;

	enum CommandType
	{
		BSphere,
		AABB,
		OBB
	};

	virtual CommandType getType() const = 0; //needed for pool sorting
};

#endif _CollisionVisualizerBaseCommand
