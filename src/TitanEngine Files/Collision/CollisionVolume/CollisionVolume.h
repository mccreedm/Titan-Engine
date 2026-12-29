//CollisionVolume.h
//MM 2026

#ifndef _CollisionVolume
#define _CollisionVolume

#include "Model.h"
#include "MathEngine.h"

class CollisionVolumeAABB;
class CollisionVolumeBSphere;
class CollisionVolumeOBB;
class CollisionVolume
{
public:
	CollisionVolume() = default;
	CollisionVolume(const CollisionVolume&) = delete; //none for now
	CollisionVolume& operator=(const CollisionVolume&) = delete;
	virtual ~CollisionVolume() = default;

	virtual void ComputeData(Model* _mod, const Matrix& _mat) = 0;
	virtual bool IntersectAccept(const CollisionVolume& other) const = 0;
	virtual bool IntersectVisit(const CollisionVolumeBSphere& other) const = 0;
	virtual bool IntersectVisit(const CollisionVolumeAABB& other) const = 0;
	virtual bool IntersectVisit(const CollisionVolumeOBB& other) const = 0;
	virtual void DebugView(const Vect& col) const = 0;
private:
};
#endif _CollisionVolume