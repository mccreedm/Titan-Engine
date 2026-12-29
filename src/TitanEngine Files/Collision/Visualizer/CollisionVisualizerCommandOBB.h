//CVCOBB.h
//MM 2026

#ifndef _CollisionVisualizerCommandOBB
#define _CollisionVisualizerCommandOBB

#include "CollisionVisualizerBaseCommand.h"
#include "MathEngine.h"


class CollisionVisualizerCommandOBB : public CollisionVisualizerBaseCommand
{
public:
	CollisionVisualizerCommandOBB() = default;
	CollisionVisualizerCommandOBB(const CollisionVisualizerCommandOBB&) = delete; //none for now
	CollisionVisualizerCommandOBB& operator=(const CollisionVisualizerCommandOBB&) = delete;
	virtual ~CollisionVisualizerCommandOBB() = default;

	virtual void Execute() override;
	virtual void Recycle(VisualizerPool* _v) override;
	void Initialize(const Matrix& _worldTF, const Vect& _min, const Vect& _max, const Vect& _col); //references because lecture said use refs when applicable
	CommandType getType() const override { return CommandType::OBB; }
private:
	Matrix worldTF;
	Vect min = Vect(0.0f, 0.0f, 0.0f); //initialized to 0s
	Vect max = Vect(0.0f, 0.0f, 0.0f); //initialized to 0s
	Vect color = Vect(0.0f, 0.0f, 0.0f); //initialized to 0s
};

#endif _CollisionVisualizerCommandOBB
