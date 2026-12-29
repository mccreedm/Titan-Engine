//CVBC.h
//MM 2026

#ifndef _CollisionVisualizerCommandBSphere
#define _CollisionVisualizerCommandBSphere

#include "CollisionVisualizerBaseCommand.h"
#include "MathEngine.h"


class CollisionVisualizerCommandBSphere : public CollisionVisualizerBaseCommand
{
public:
	CollisionVisualizerCommandBSphere() = default;
	CollisionVisualizerCommandBSphere(const CollisionVisualizerCommandBSphere&) = delete; //none for now
	CollisionVisualizerCommandBSphere& operator=(const CollisionVisualizerCommandBSphere&) = delete;
	virtual ~CollisionVisualizerCommandBSphere() = default;

	virtual void Execute() override;
	virtual void Recycle(VisualizerPool* _v) override;
	CommandType getType() const override { return CommandType::BSphere; }
	void Initialize(const Vect& cent, float rad, const Vect& _col); //references because lecture said use refs when applicable
private:
	Vect center = Vect(0.0f, 0.0f, 0.0f); //initialized to 0s
	float radius = 0.0f;
	Vect color = Vect(0.0f, 0.0f, 0.0f); //initialized to 0s
};

#endif _CollisionVisualizerCommandBSphere
