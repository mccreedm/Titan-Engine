//CVBS.h
//MM 2026

#ifndef _CollisionVolumeBSphere
#define _CollisionVolumeBSphere

#include "MathEngine.h"
#include "CollisionVolume.h"
#include "Model.h"

class CollisionVolumeOBB;
class CollisionVolumeAABB;

class CollisionVolumeBSphere : public CollisionVolume, public Align16
{
public:
	CollisionVolumeBSphere() = default;
	CollisionVolumeBSphere(const CollisionVolumeBSphere&) = delete; //none for now
	CollisionVolumeBSphere& operator=(const CollisionVolumeBSphere&) = delete;
	virtual ~CollisionVolumeBSphere() = default;

	const Vect& getCenter() const { return Center; }
	float getRadius() const { return radius; }

	virtual void ComputeData(Model* _mod, const Matrix& _mat) override;
	virtual bool IntersectAccept(const CollisionVolume& other) const override;
	virtual bool IntersectVisit(const CollisionVolumeBSphere& other) const override;
	virtual bool IntersectVisit(const CollisionVolumeAABB& other) const override;
	virtual bool IntersectVisit(const CollisionVolumeOBB& other) const override;
	virtual void DebugView(const Vect& col) const override;

private:
	Vect Center;
	float radius;
};
#endif _CollisionVolumeBSphere