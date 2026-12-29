//PWMathTools.h
//MM 2026

#ifndef _PWMathTools
#define _PWMathTools

#include "Model.h"
#include "../Collision/CollisionVolume/CollisionVolumeBSphere.h"
#include "../Collision/CollisionVolume/CollisionVolumeAABB.h"
#include "../Collision/CollisionVolume/CollisionVolumeOBB.h"

class CollisionVolumeAABB;
class CollisionVolumeOBB;
class CollisionVolumeBSphere;
class CollisionVolume;
class PWMathTools
{
public:
	PWMathTools() = default;
	PWMathTools(const PWMathTools&) = delete; //none for now
	PWMathTools& operator=(const PWMathTools&) = delete;
	virtual ~PWMathTools() = default;

	//basic function
	static bool Intersect(const CollisionVolume& _a, const CollisionVolume& _b);

	//BS
	static bool Intersect(const CollisionVolumeBSphere& _a, const CollisionVolumeBSphere& _b);
	static bool Intersect(const CollisionVolumeBSphere& _a, const CollisionVolumeAABB& _b);
	static bool Intersect(const CollisionVolumeBSphere& _a, const CollisionVolumeOBB& _b);

	//AABB
	static bool Intersect(const CollisionVolumeAABB& _a, const CollisionVolumeAABB& _b);
	static bool Intersect(const CollisionVolumeAABB& _a, const CollisionVolumeBSphere& _b);
	static bool Intersect(const CollisionVolumeAABB& _a, const CollisionVolumeOBB& _b);

	//OBB
	static bool Intersect(const CollisionVolumeOBB& _a, const CollisionVolumeOBB& _b);
	static bool Intersect(const CollisionVolumeOBB& _a, const CollisionVolumeBSphere& _b);
	static bool Intersect(const CollisionVolumeOBB& _a, const CollisionVolumeAABB& _b);

	//helpers
	static Vect clampCenter(const Vect& _min, const Vect& _max, Vect center);
	static bool isPointInBSphere(const Vect& _p, const CollisionVolumeBSphere& _b);
	static bool isPointInAABB(const Vect& _p, const CollisionVolumeAABB& _b);
	static bool isPointInOBB(const Vect& _p, const CollisionVolumeOBB& _b);
	static bool isPointMath(const Vect& _p, const Vect& _min, const Vect& _max);
	static bool axisIntervalTest(const Vect& aMin, const Vect& aMax, const Vect& bMin, const Vect& bMax);
	static Vect normalizeVect(const Vect& a);
	static float projectionLength(const Vect& _a, const Vect& _b);
	static Vect vectProjection(const Vect& _a, const Vect& _b);

	//terrain
	static int getPixelIndex(int i, int j, int width);
	static int getVertexIndex(int i, int j, int width);
	static int getTriIndex(int i, int j, int width);
	static int getCellIndex(int i, int j, int width);
private:
};
#endif _PWMathTools