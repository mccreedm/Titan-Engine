//CVOBB.h
//MM 2026

#ifndef _CollisionVolumeOBB
#define _CollisionVolumeOBB

#include "MathEngine.h"
#include "CollisionVolume.h"
#include "CollisionVolumeBoundingBoxBase.h"
#include "CollisionVolumeBSphere.h"
#include "Model.h"

class CollisionVolumeAABB;

class CollisionVolumeOBB : public CollisionVolumeBoundingBoxBase
{
public:
	CollisionVolumeOBB() = default;
	CollisionVolumeOBB(const CollisionVolumeOBB&) = delete; //none for now
	CollisionVolumeOBB& operator=(const CollisionVolumeOBB&) = delete;
	virtual ~CollisionVolumeOBB() = default;

	virtual void ComputeData(Model* _mod, const Matrix& _mat) override;
	virtual bool IntersectAccept(const CollisionVolume& other) const override;
	virtual bool IntersectVisit(const CollisionVolumeOBB& other) const override;
	virtual bool IntersectVisit(const CollisionVolumeAABB& other) const override;
	virtual bool IntersectVisit(const CollisionVolumeBSphere& other) const override;
	virtual void DebugView(const Vect& col) const override;

private:
	//for initialization
	bool isInitialized = false;
};
#endif _CollisionVolumeOBB