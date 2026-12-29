//VisualizerPool.cpp
//MM 2026
#include "VisualizerPool.h"
#include "CollisionVisualizerBaseCommand.h"
#include "CollisionVisualizerCommandBSphere.h"
#include "CollisionVisualizerCommandAABB.h"
#include "CollisionVisualizerCommandOBB.h"

VisualizerPool::VisualizerPool()
{
}

VisualizerPool::~VisualizerPool()
{
	while (!recycledSpheres.empty())
	{
		if (recycledSpheres.top() != nullptr)
		{
			delete recycledSpheres.top();
			recycledSpheres.pop();
		}
	}
	while (!recycledAABBs.empty())
	{
		if (recycledAABBs.top() != nullptr)
		{
			delete recycledAABBs.top();
			recycledAABBs.pop();
		}
	}
	while (!recycledOBBs.empty())
	{
		if (recycledOBBs.top() != nullptr)
		{
			delete recycledOBBs.top();
			recycledOBBs.pop();
		}
	}
}

CollisionVisualizerCommandBSphere* VisualizerPool::getBSC()
{
	CollisionVisualizerCommandBSphere* c;

	if (recycledSpheres.empty())
	{
		c = new CollisionVisualizerCommandBSphere();
	}
	else
	{

		c = recycledSpheres.top();
		recycledSpheres.pop();

	}

	return c;
}

CollisionVisualizerCommandAABB* VisualizerPool::getAABB()
{
	CollisionVisualizerCommandAABB* a;

	if (recycledAABBs.empty())
	{
		a = new CollisionVisualizerCommandAABB();
	}
	else
	{

		a = recycledAABBs.top();
		recycledAABBs.pop();

	}

	return a;
}

CollisionVisualizerCommandOBB* VisualizerPool::getOBB()
{
	CollisionVisualizerCommandOBB* o;

	if (recycledOBBs.empty())
	{
		o = new CollisionVisualizerCommandOBB();
	}
	else
	{

		o = recycledOBBs.top();
		recycledOBBs.pop();

	}

	return o;
}

void VisualizerPool::returnCmd(CollisionVisualizerBaseCommand* blank)
{
	switch (blank->getType())
	{
	case CollisionVisualizerBaseCommand::CommandType::BSphere:
		returnBSC(static_cast<CollisionVisualizerCommandBSphere*>(blank));
		break;
	case CollisionVisualizerBaseCommand::CommandType::AABB:
		returnAABB(static_cast<CollisionVisualizerCommandAABB*>(blank));
		break;
	case CollisionVisualizerBaseCommand::CommandType::OBB:
		returnOBB(static_cast<CollisionVisualizerCommandOBB*>(blank));
		break;
	}
}

void VisualizerPool::returnBSC(CollisionVisualizerCommandBSphere* b)
{
	recycledSpheres.push(b);
}

void VisualizerPool::returnAABB(CollisionVisualizerCommandAABB* a)
{
	recycledAABBs.push(a);
}

void VisualizerPool::returnOBB(CollisionVisualizerCommandOBB* o)
{
	recycledOBBs.push(o);
}
