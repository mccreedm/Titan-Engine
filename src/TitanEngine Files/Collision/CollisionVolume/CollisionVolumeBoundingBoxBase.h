//CVB3.h
//MM 2026

#ifndef _CollisionVolumeBoundingBoxBase
#define _CollisionVolumeBoundingBoxBase

#include "MathEngine.h"
#include "CollisionVolume.h"
#include "Model.h"

class CollisionVolumeBoundingBoxBase : public CollisionVolume, public Align16
{
public:
	CollisionVolumeBoundingBoxBase() = default;
	CollisionVolumeBoundingBoxBase(const CollisionVolumeBoundingBoxBase&) = delete; //none for now
	CollisionVolumeBoundingBoxBase& operator=(const CollisionVolumeBoundingBoxBase&) = delete;
	virtual ~CollisionVolumeBoundingBoxBase() = default;

	Matrix getWorld() const { return world; }
	Vect getMin() const { return min; }
	Vect getMax() const { return max; }

	Vect getWorldCenter() const { return worldCenter; }
	Vect getHalfDiag() const { return halfDiag; }
	Vect getSFS() const { return scaleFactorSquared; }

protected:
	//for defining OBB / AABB
	Matrix world;
	Vect min;
	Vect max;

	//for collisions
	Vect worldCenter;
	Vect halfDiag;
	Vect scaleFactorSquared;
};
#endif _CollisionVolumeBoundingBoxBase