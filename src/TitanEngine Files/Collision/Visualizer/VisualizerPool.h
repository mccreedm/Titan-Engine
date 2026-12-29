// VisualizerPool
// MM 2025 - based on AB 2019

#ifndef _VisualizerPool
#define _VisualizerPool

#include <stack>
class CollisionVisualizerBaseCommand;
class CollisionVisualizerCommandBSphere;
class CollisionVisualizerCommandAABB;
class CollisionVisualizerCommandOBB;

class VisualizerPool
{
private:
	std::stack<CollisionVisualizerCommandBSphere*> recycledSpheres;
	std::stack<CollisionVisualizerCommandAABB*> recycledAABBs;
	std::stack<CollisionVisualizerCommandOBB*> recycledOBBs;

public:
	VisualizerPool();
	VisualizerPool(const VisualizerPool&) = delete;
	VisualizerPool& operator=(const VisualizerPool&) = delete;
	~VisualizerPool();

	CollisionVisualizerCommandBSphere* getBSC();
	CollisionVisualizerCommandAABB* getAABB();
	CollisionVisualizerCommandOBB* getOBB();

	void returnCmd(CollisionVisualizerBaseCommand* blank);
	void returnBSC(CollisionVisualizerCommandBSphere* b);
	void returnAABB(CollisionVisualizerCommandAABB* a);
	void returnOBB(CollisionVisualizerCommandOBB* o);
};


#endif _VisualizerPool


