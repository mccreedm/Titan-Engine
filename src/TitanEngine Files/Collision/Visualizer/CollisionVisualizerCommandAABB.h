//CVCAABB.h
//MM 2026

#ifndef _CollisionVisualizerCommandAABB
#define _CollisionVisualizerCommandAABB

#include "CollisionVisualizerBaseCommand.h"
#include "MathEngine.h"


class CollisionVisualizerCommandAABB : public CollisionVisualizerBaseCommand
{
public:
	CollisionVisualizerCommandAABB() = default;
	CollisionVisualizerCommandAABB(const CollisionVisualizerCommandAABB&) = delete; //none for now
	CollisionVisualizerCommandAABB& operator=(const CollisionVisualizerCommandAABB&) = delete;
	virtual ~CollisionVisualizerCommandAABB() = default;

	virtual void Execute() override;
	virtual void Recycle(VisualizerPool* _v) override;
	CommandType getType() const override { return CommandType::AABB; }
	void Initialize(const Vect& _min, const Vect& _max, const Vect& _col); //references because lecture said use refs when applicable
private:
	Vect min = Vect(0.0f, 0.0f, 0.0f); //initialized to 0s
	Vect max = Vect(0.0f, 0.0f, 0.0f); //initialized to 0s
	Vect color = Vect(0.0f, 0.0f, 0.0f); //initialized to 0s
};

#endif _CollisionVisualizerCommandAABB
