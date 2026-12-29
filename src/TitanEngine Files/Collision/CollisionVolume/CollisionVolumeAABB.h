//CVAABB.h
//MM 2026

#ifndef _CollisionVolumeAABB
#define _CollisionVolumeAABB

#include "MathEngine.h"
#include "CollisionVolume.h"
#include "CollisionVolumeBoundingBoxBase.h"
#include "CollisionVolumeBSphere.h"
#include "Model.h"

class CollisionVolumeOBB;

class CollisionVolumeAABB : public CollisionVolumeBoundingBoxBase
{
public:
	CollisionVolumeAABB() = default;
	CollisionVolumeAABB(const CollisionVolumeAABB&) = delete; //none for now
	CollisionVolumeAABB& operator=(const CollisionVolumeAABB&) = delete;
	virtual ~CollisionVolumeAABB() = default;

	virtual void ComputeData(Model* _mod, const Matrix& _mat) override;
	virtual bool IntersectAccept(const CollisionVolume& other) const override;
	virtual bool IntersectVisit(const CollisionVolumeAABB& other) const override;
	virtual bool IntersectVisit(const CollisionVolumeBSphere& other) const override;
	virtual bool IntersectVisit(const CollisionVolumeOBB& other) const override;
	virtual void DebugView(const Vect& col) const override;

	void setMinMax(Vect& _min, Vect& _max);

private:
};
#endif _CollisionVolumeAABB