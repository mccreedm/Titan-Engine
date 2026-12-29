#include "PWMathTools.h"
//PWMathTools.cpp
//MM 2026

#include "../Scene/Scene.h"
#include "../Collision/CollisionVolume/CollisionVolumeBSphere.h"
#include "../Collision/CollisionVolume/CollisionVolume.h"
#include <list>

/// <summary>
/// \ingroup Math PWMathTools Collision CollisionVolumeBSphere
/// This intersection function returns true if it calculates an intersection between the provided BSpheres.<br>
/// The formula for BSphere intersection is as follows: ((C1 - C2) * (C1 - C2) < (r1 + r2)^2)<br>
/// This function implements that formula through the following process:<br>
/// (1) Calculates the sum of the spheres' radii before squaring it.<br>
/// (2) Finds the difference of the spheres' centers.<br>
/// (3) Compares the sum squared and the magnitude squared of the center difference - if centDiff.magSqr() < radSquared, there's an intersection.
/// </summary>
/// <param name="_a"></param>
/// <param name="_b"></param>
/// <returns></returns>
bool PWMathTools::Intersect(const CollisionVolumeBSphere& _a, const CollisionVolumeBSphere& _b)
{
	//for center C1 & C2 and radii r1 & r2, if ||C1 - C2|| < r1 + r2 then there is intersection, see Gam325 Lecture 8 slide 23
	//i'll use the A (Better) version here: (C1 - C2) * (C1 - C2) < (r1 + r2)^2
	float sumRad = _a.getRadius() + _b.getRadius();
	float radSquared = sumRad * sumRad;

	//we have to do vector magnitude * vector magnitude
	//I use the Math.h magsq function here.
	Vect centDiff = _a.getCenter() - _b.getCenter();
	return centDiff.magSqr() <= radSquared;
}

/// <summary>
/// \ingroup Math PWMathTools Collision CollisionVolumeBSphere CollisionVolumeAABB
/// This intersection function returns true if it calculates an intersection between the provided BSphere and AABB.<br>
/// This is one of two functions that perform this - the other swaps the order of the parameters for user friendliness.<br>
/// This is calculated through the following process:<br>
/// (1) Retrieves and clamps the center of the BSphere to the min/max bounds of the AABB.<br>
/// (2) Calls the isPointInBSphere function using the clamped point and BSphere to determine if there is an intersection.
/// </summary>
/// <param name="_a"></param>
/// <param name="_b"></param>
/// <returns></returns>
bool PWMathTools::Intersect(const CollisionVolumeBSphere& _a, const CollisionVolumeAABB& _b)
{
	//get center
	Vect center = _a.getCenter();

	//clamp the center
	Vect clampedPt = clampCenter(_b.getMin(), _b.getMax(), center);

	return isPointInBSphere(clampedPt, _a);
}

/// <summary>
/// \ingroup Math PWMathTools Collision CollisionVolumeBSphere CollisionVolumeOBB
/// This intersection function returns true if it calculates an intersection between the provided BSphere and OBB.<br>
/// This is one of two functions that perform this - the other swaps the order of the parameters for user friendliness.<br>
/// This is calculated through the following process:<br>
/// (1) Finds the inverse of the OBB's world matrix.<br>
/// (2) Finds the local center of the BSphere and moves it to the OBB's local space using the matrix calculated in step 1.<br>
/// (3) Clamps the above center point to the OBB's local space.<br>
/// (4) Moves the clamped point to world space.<br>
/// (5) Tests if the point calculated in step 4 is in the BSphere - if true, there is an intersection.
/// </summary>
/// <param name="_a"></param>
/// <param name="_b"></param>
/// <returns></returns>
bool PWMathTools::Intersect(const CollisionVolumeBSphere& _a, const CollisionVolumeOBB& _b)
{
	//get inverse
	Matrix bWorldInv = _b.getWorld().getInv();

	//move center of BS to local space
	Vect localCenter = _a.getCenter() * bWorldInv;

	//clamp to OBB - LOCAL SPACE
	Vect clampedC = clampCenter(_b.getMin(), _b.getMax(), localCenter);

	//move clamped pt to WORLD SPACE
	Vect worldClampedC = clampedC * _b.getWorld();

	//test for intersection
	return isPointInBSphere(worldClampedC, _a);
}

/// <summary>
/// \ingroup Math PWMathTools Collision CollisionVolumeAABB
/// This is calculated through the following process:<br>
/// This is done by performing an axis interval test on both AABB's min/max points.<br>
/// If the interval test returns true, there is an intersection.
/// </summary>
/// <param name="_a"></param>
/// <param name="_b"></param>
/// <returns></returns>
bool PWMathTools::Intersect(const CollisionVolumeAABB& _a, const CollisionVolumeAABB& _b)
{
	//if intervals min and max pt dont intersect no collision
	//so lets test it
	Vect aMin = _a.getMin();
	Vect aMax = _a.getMax();
	Vect bMin = _b.getMin();
	Vect bMax = _b.getMax();

	return axisIntervalTest(aMin, aMax, bMin, bMax);
}

/// <summary>
/// \ingroup Math PWMathTools Collision CollisionVolumeBSphere CollisionVolumeAABB
/// This intersection function returns true if it calculates an intersection between the provided BSphere and AABB.<br>
/// This is one of two functions that perform this - the other swaps the order of the parameters for user friendliness.<br>
/// This is calculated through the following process:<br>
/// (1) Retrieves and clamps the center of the BSphere to the min/max bounds of the AABB.<br>
/// (2) Calls the isPointInBSphere function using the clamped point and BSphere to determine if there is an intersection.
/// </summary>
/// <param name="_a"></param>
/// <param name="_b"></param>
/// <returns></returns>
bool PWMathTools::Intersect(const CollisionVolumeAABB& _a, const CollisionVolumeBSphere& _b)
{
	//get center
	Vect center = _b.getCenter();

	//clamp the center
	Vect clampedPt = clampCenter(_a.getMin(), _a.getMax(), center);

	//if the point is inside the BS, there's a collision, so similar logic to the above BS-BS collision
	// except instead of one of the centers, we use our clamped pt

	return isPointInBSphere(clampedPt, _b);
}

/// <summary>
/// \ingroup Math PWMathTools Collision CollisionVolumeOBB CollisionVolumeAABB
/// This intersection function returns true if it calculates an intersection between the provided OBB and AABB.<br>
/// This is one of two functions that perform this - the other swaps the order of the parameters for user friendliness.<br>
/// This is calculated through the following process:<br>
/// (1) Retrieve's B's world sphere and pushes its normals into our axes list.<br>
/// (2) Defines the face normals of A (default axes since its an AXIS-ALIGNED bounding box) and pushes them back.<br>
/// (3) A double nested for loop computes all of the necessary cross products.<br>
/// (4) Gets the difference between the world centers of the AABB and OBB.<br>
/// (5) Iterating through all of our axis, it does the following:<br>
/// (6) Normalizes the axis, gets its length, and makes sure it's not trivially small.<br>
/// (7) Finds the top of our equation |(C2 - C1) * v | / ||v|| by finding the absolute value of the dot product of the world center difference and the normalized axis.<br>
/// (8) Retrieves the half diagonals of the AABB and OBB and multiplies half diagonal A's XYZ values by our axis' XYZ values, creating the Projection of A.<br>
/// (9) Creates our Projection of B through getting the dot product of the OBB's axes and the normalized axis, then multiplying by the half diagonal B's XYZ values.<br>
/// (10) Compares D > pA + pB - if false, then there's an overlap.
/// </summary>
/// <param name="_a"></param>
/// <param name="_b"></param>
/// <returns></returns>
bool PWMathTools::Intersect(const CollisionVolumeAABB& _a, const CollisionVolumeOBB& _b)
{
	Matrix bWorld = _b.getWorld();

	//to iterate through
	std::list<Vect> axes;
	std::list<Vect> aAxes = { Vect(1,0,0), Vect(0,1,0), Vect(0,0,1) };
	std::list<Vect> bAxes;

	//face normals of B
	Vect b0 = bWorld.get(ROW_0);
	Vect b1 = bWorld.get(ROW_1);
	Vect b2 = bWorld.get(ROW_2);
	bAxes.push_back(b0);
	bAxes.push_back(b1);
	bAxes.push_back(b2);

	for (const Vect& a : aAxes)
	{
		axes.push_back(a);
	}

	for (const Vect& b : bAxes)
	{
		axes.push_back(b);
	}

	for (const Vect& a : aAxes)
	{
		for (const Vect& b : bAxes)
		{
			axes.push_back(a.cross(b));
		}
	}

	//needed for top of D equation
	Vect diff = _b.getWorldCenter() - _a.getWorldCenter();
	auto i = axes.begin();
	while (i != axes.end())
	{

		//remove direction for simplicity
		Vect axis = *i;

		float aLen = axis.magSqr();

		//implicitly true according to slides, so let's not risk /0 error and skip
		if (aLen < FLT_EPSILON)
		{
			i++;
			continue;
		}

		Vect normalizedAxis = normalizeVect(*i);

		//top of d computation - dot product of diff and the normalized axis - IF WE DO THIS, WE DON'T HAVE TO DIVIDE BY LENGTH
		float dTop = fabs(diff.dot(normalizedAxis));

		//D itself
		float D = dTop;

		//retrieve half diag vects from OBBs
		Vect halfDiagsA = _a.getHalfDiag();
		Vect halfDiagsB = _b.getHalfDiag();

		float pA = fabs(normalizedAxis.X()) * halfDiagsA.X() + 
			fabs(normalizedAxis.Y()) * halfDiagsA.Y() + 
			fabs(normalizedAxis.Z()) * halfDiagsA.Z();

		float pB = fabs(normalizedAxis.dot(b0)) * halfDiagsB.X() + 
			fabs(normalizedAxis.dot(b1)) * halfDiagsB.Y() + 
			fabs(normalizedAxis.dot(b2)) * halfDiagsB.Z();

		//if max projections < D then no overlap
		if (D > pA + pB) return false;

		i++;
	}

	//if we've made it to this line, there's a collision
	return true;
}

/// <summary>
/// \ingroup Math PWMathTools Collision CollisionVolumeOBB
/// This intersection function returns true if it calculates an intersection between the provided OOBs.<br>
/// This is one of two functions that perform this - the other swaps the order of the parameters for user friendliness.<br>
/// This is calculated through the following process:<br>
/// (1) Retrieve's B's world sphere and pushes its normals into our axes list.<br>
/// (2) Defines the face normals of A (default axes since its an AXIS-ALIGNED bounding box) and pushes them back.<br>
/// (3) A double nested for loop computes all of the necessary cross products.<br>
/// (4) Gets the difference between the world centers of the AABB and OBB.<br>
/// (5) Iterating through all of our axis, it does the following:<br>
/// (6) Normalizes the axis, gets its length, and makes sure it's not trivially small.<br>
/// (7) Finds the top of our equation |(C2 - C1) * v | / ||v|| by finding the absolute value of the dot product of the world center difference and the normalized axis.<br>
/// (8) Retrieves the half diagonals of the AABB and OBB.<br>
/// (9) Gets the dot product of OBB 1's axes and the normalized axis and multiplies those XYZ values by half diagonal A's XYZ values, creating the Projection of A.<br>
/// (9) Creates our Projection of B through getting the dot product of the OBB 2's axes and the normalized axis, then multiplying by B's half diagonals.<br>
/// (10) Compares D > pA + pB - if false, then there's an overlap.
/// </summary>
/// <param name="_a"></param>
/// <param name="_b"></param>
/// <returns></returns>
bool PWMathTools::Intersect(const CollisionVolumeOBB& _a, const CollisionVolumeOBB& _b)
{
	Matrix aWorld = _a.getWorld();
	Matrix bWorld = _b.getWorld();

	//to iterate through
	std::list<Vect> axes;
	std::list<Vect> aAxes;
	std::list<Vect> bAxes;

	//face normals of A
	Vect aNorm0 = aWorld.get(ROW_0);
	Vect aNorm1 = aWorld.get(ROW_1);
	Vect aNorm2 = aWorld.get(ROW_2);
	aAxes.push_back(aNorm0);
	aAxes.push_back(aNorm1);
	aAxes.push_back(aNorm2);

	//face normals of B
	Vect bNorm0 = bWorld.get(ROW_0);;
	Vect bNorm1 = bWorld.get(ROW_1);;
	Vect bNorm2 = bWorld.get(ROW_2);;
	bAxes.push_back(bNorm0);
	bAxes.push_back(bNorm1);
	bAxes.push_back(bNorm2);

	for (const Vect& a : aAxes)
	{
		axes.push_back(a);
	}

	for (const Vect& b : bAxes)
	{
		axes.push_back(b);
	}

	for (const Vect& a : aAxes)
	{
		for (const Vect& b : bAxes)
		{
			axes.push_back(a.cross(b));
		}
	}

	//needed for top of D equation
	Vect diff = _b.getWorldCenter() - _a.getWorldCenter();
	for (auto i = axes.begin(); i != axes.end(); i++)
	{
		//Formula: (* is dot product)
		//
		//	|(C2 - C1) * v |
		//	----------------
		//		||v||
		//

		//implicitly true according to slides, so let's not risk /0 error and skip
		if (i->magSqr() < FLT_EPSILON) continue;

		//remove direction for simplicity
		Vect normalizedAxis = normalizeVect(*i);

		//top of d computation - dot product of diff and the normalized axis - IF WE DO THIS, WE DON'T HAVE TO DIVIDE BY LENGTH
		float dTop = fabs(diff.dot(normalizedAxis));

		//D itself
		float D = dTop;
		
		//retrieve half diag vects from OBBs
		Vect halfDiagsA = _a.getHalfDiag();
		Vect halfDiagsB = _b.getHalfDiag();

		float pA = fabs(normalizedAxis.dot(aNorm0)) * halfDiagsA.X() 
			+ fabs(normalizedAxis.dot(aNorm1)) * halfDiagsA.Y() + 
			fabs(normalizedAxis.dot(aNorm2)) * halfDiagsA.Z();

		float pB = fabs(normalizedAxis.dot(bNorm0)) * halfDiagsB.X() + 
			fabs(normalizedAxis.dot(bNorm1)) * halfDiagsB.Y() + 
			fabs(normalizedAxis.dot(bNorm2)) * halfDiagsB.Z();

		//if max projections < D then no overlap
		if (D > pA + pB) return false;
	}

	//if we've made it to this line, there's a collision
	return true;
}

/// <summary>
/// \ingroup Math PWMathTools Collision CollisionVolumeBSphere CollisionVolumeOBB
/// This intersection function returns true if it calculates an intersection between the provided BSphere and OBB.<br>
/// This is one of two functions that perform this - the other swaps the order of the parameters for user friendliness.<br>
/// This is calculated through the following process:<br>
/// (1) Finds the inverse of the OBB's world matrix.<br>
/// (2) Finds the local center of the BSphere and moves it to the OBB's local space using the matrix calculated in step 1.<br>
/// (3) Clamps the above center point to the OBB's local space.<br>
/// (4) Moves the clamped point to world space.<br>
/// (5) Tests if the point calculated in step 4 is in the BSphere - if true, there is an intersection.
/// </summary>
/// <param name="_a"></param>
/// <param name="_b"></param>
/// <returns></returns>
bool PWMathTools::Intersect(const CollisionVolumeOBB& _a, const CollisionVolumeBSphere& _b)
{
	//get inverse
	Matrix aWorldInv = _a.getWorld().getInv();

	//move center of BS to local space
	Vect localCenter = _b.getCenter() * aWorldInv;

	//clamp to OBB - LOCAL SPACE
	Vect clampedC = clampCenter(_a.getMin(), _a.getMax(), localCenter);

	//move clamped pt to WORLD SPACE
	Vect worldClampedC = clampedC * _a.getWorld();

	//test for intersection
	return isPointInBSphere(worldClampedC, _b);
}

/// <summary>
/// \ingroup Math PWMathTools Collision CollisionVolumeOBB CollisionVolumeAABB
/// This intersection function returns true if it calculates an intersection between the provided OBB and AABB.<br>
/// This is one of two functions that perform this - the other swaps the order of the parameters for user friendliness.<br>
/// This is calculated through the following process:<br>
/// (1) Retrieve's B's world sphere and pushes its normals into our axes list.<br>
/// (2) Defines the face normals of A (default axes since its an AXIS-ALIGNED bounding box) and pushes them back.<br>
/// (3) A double nested for loop computes all of the necessary cross products.<br>
/// (4) Gets the difference between the world centers of the AABB and OBB.<br>
/// (5) Iterating through all of our axis, it does the following:<br>
/// (6) Normalizes the axis, gets its length, and makes sure it's not trivially small.<br>
/// (7) Finds the top of our equation |(C2 - C1) * v | / ||v|| by finding the absolute value of the dot product of the world center difference and the normalized axis.<br>
/// (8) Retrieves the half diagonals of the AABB and OBB and multiplies half diagonal A's XYZ values by our axis' XYZ values, creating the Projection of A.<br>
/// (9) Creates our Projection of B through getting the dot product of the OBB's axes and the normalized axis, then multiplying by the half diagonal B's XYZ values.<br>
/// (10) Compares D > pA + pB - if false, then there's an overlap.
/// </summary>
/// <param name="_a"></param>
/// <param name="_b"></param>
/// <returns></returns>
bool PWMathTools::Intersect(const CollisionVolumeOBB& _a, const CollisionVolumeAABB& _b)
{
	Matrix aWorld = _a.getWorld();

	//to iterate through
	std::list<Vect> axes;
	std::list<Vect> bAxes = { Vect(1,0,0), Vect(0,1,0), Vect(0,0,1) };
	std::list<Vect> aAxes;

	//face normals of B
	Vect a0 = aWorld.get(ROW_0);
	Vect a1 = aWorld.get(ROW_1);
	Vect a2 = aWorld.get(ROW_2);
	aAxes.push_back(a0);
	aAxes.push_back(a1);
	aAxes.push_back(a2);

	for (const Vect& a : aAxes)
	{
		axes.push_back(a);
	}

	for (const Vect& b : bAxes)
	{
		axes.push_back(b);
	}

	for (const Vect& a : aAxes)
	{
		for (const Vect& b : bAxes)
		{
			axes.push_back(a.cross(b));
		}
	}

	//needed for top of D equation
	Vect diff = _b.getWorldCenter() - _a.getWorldCenter();
	auto i = axes.begin();
	while (i != axes.end())
	{

		//remove direction for simplicity
		Vect axis = *i;

		float aLen = axis.magSqr();

		//implicitly true according to slides, so let's not risk /0 error and skip
		if (aLen < FLT_EPSILON)
		{
			i++;
			continue;
		}

		Vect normalizedAxis = normalizeVect(*i);

		//top of d computation - dot product of diff and the normalized axis - IF WE DO THIS, WE DON'T HAVE TO DIVIDE BY LENGTH
		float dTop = fabs(diff.dot(normalizedAxis));

		//D itself
		float D = dTop;

		//retrieve half diag vects from OBBs
		Vect halfDiagsA = _a.getHalfDiag();
		Vect halfDiagsB = _b.getHalfDiag();

		float pB = fabs(normalizedAxis.X()) * halfDiagsA.X() +
			fabs(normalizedAxis.Y()) * halfDiagsA.Y() +
			fabs(normalizedAxis.Z()) * halfDiagsA.Z();

		float pA = fabs(normalizedAxis.dot(a0)) * halfDiagsB.X() +
			fabs(normalizedAxis.dot(a1)) * halfDiagsB.Y() +
			fabs(normalizedAxis.dot(a2)) * halfDiagsB.Z();

		//if max projections < D then no overlap
		if (D > pA + pB) return false;

		i++;
	}

	//if we've made it to this line, there's a collision
	return true;
}

/// <summary>
/// \ingroup Math PWMathTools Collision CollisionVolumeBSphere CollisionVolumeAABB CollisionVolumeOBB
/// Clamps the given point to the bounds specified by the given min/max vectors.<br>
/// This is performed by clamping the individual XYZ values using std::min and std::max.
/// </summary>
/// <param name="_min"></param>
/// <param name="_max"></param>
/// <param name="center"></param>
/// <returns></returns>
Vect PWMathTools::clampCenter(const Vect& _min, const Vect& _max, Vect center)
{
	Vect clampedPt;
	//the following math clamps X,Y,Z to the lowest / highest point IF they fall outside the boundaries. if not, proceed as usual
	clampedPt.X() = std::max(_min.X(), std::min(center.X(), _max.X()));
	clampedPt.Y() = std::max(_min.Y(), std::min(center.Y(), _max.Y()));
	clampedPt.Z() = std::max(_min.Z(), std::min(center.Z(), _max.Z()));

	return clampedPt;

}

/// <summary>
/// \ingroup Math PWMathTools Collision CollisionVolumeBSphere CollisionVolumeAABB CollisionVolumeOBB
/// Determines whether a given point is in a given BSphere through the following process:<br>
/// (1) Calculates the difference between the point and the BSphere's center.<br>
/// (2) Finds the radius squared of the BSphere.<br>
/// (3) Compares the magnitude squared of the difference and the radius squared - if diff.magSqr() <= radSqr, there's an intersection.
/// </summary>
/// <param name="_p"></param>
/// <param name="_b"></param>
/// <returns></returns>
bool PWMathTools::isPointInBSphere(const Vect& _p, const CollisionVolumeBSphere& _b)
{
	Vect diff = _p - _b.getCenter();
	float radSqr = _b.getRadius() * _b.getRadius();
	return diff.magSqr() <= radSqr;
}

/// <summary>
/// \ingroup Math PWMathTools Collision CollisionVolumeBSphere CollisionVolumeAABB CollisionVolumeOBB
/// Determines whether a given point is in a given AABB through the following process:<br>
/// (1) Gets the minimum and maximum of the AABB.<br>
/// (2) Checks if the given point is within the bounds of the min/max using the isPointMath function (see isPointMath function definition for the process).<br>
/// (3) Returns true if point P is in the AABB.
/// </summary>
/// <param name="_p"></param>
/// <param name="_b"></param>
/// <returns></returns>
bool PWMathTools::isPointInAABB(const Vect& _p, const CollisionVolumeAABB& _b)
{
	//if bMin < _p < bMax, true
	Vect bMin = _b.getMin();
	Vect bMax = _b.getMax();
	return isPointMath(_p, bMin, bMax);
}

/// <summary>
/// \ingroup Math PWMathTools Collision CollisionVolumeBSphere CollisionVolumeAABB CollisionVolumeOBB
/// Determines whether a given point is in a given OBB through the following process:<br>
/// (1) Gets the inverse of the OBB's world matrix.<br>
/// (2) Moves the point to local space using said inverse.<br>
/// (3) Gets the half diagonals of the OBB.<br> 
/// (4) Checks if the given point is within the bounds of the min/max using the isPointMath function (see isPointMath function definition for the process).<br>
/// (5) Returns true if point P is in the OBB.
/// </summary>
/// <param name="_p"></param>
/// <param name="_b"></param>
/// <returns></returns>
bool PWMathTools::isPointInOBB(const Vect& _p, const CollisionVolumeOBB& _b)
{
	//get inverse
	Matrix bWorldInv = _b.getWorld().getInv();

	//move p to local space
	Vect localP = _p * bWorldInv;

	//get half diags
	Vect halfDiagTmp = _b.getHalfDiag();
	
	//the extents define the bounds of our OBB in local space
	//so we can use halfDiag and -halfDiag as max/min
	return isPointMath(localP, -halfDiagTmp, halfDiagTmp);

}

/// <summary>
/// \ingroup Math PWMathTools Collision CollisionVolumeBSphere CollisionVolumeAABB CollisionVolumeOBB
/// Checks if the given point is within the bounds of the min/max by doing the following:<br>
/// (1) Compares the X value of point P to the min & max X values, seeing if it falls into the bounds.<br>
/// (2) Compares the Y value of point P to the min & max Y values, seeing if it falls into the bounds.<br>
/// (3) Compares the Z value of point P to the min & max Z values, seeing if it falls into the bounds.<br>
/// (4) If all of the above are true, the axis interval test has been passed.
/// </summary>
/// <param name="_p"></param>
/// <param name="_min"></param>
/// <param name="_max"></param>
/// <returns></returns>
bool PWMathTools::isPointMath(const Vect& _p, const Vect& _min, const Vect& _max)
{
	//axis interval test
	return (_p.X() >= _min.X() && _p.X() <= _max.X() &&
		_p.Y() >= _min.Y() && _p.Y() <= _max.Y() &&
		_p.Z() >= _min.Z() && _p.Z() <= _max.Z());
}

/// <summary>
/// \ingroup Math PWMathTools Collision CollisionVolumeBSphere CollisionVolumeAABB CollisionVolumeOBB
/// Performs an axis interval test by doing the following:<br>
/// (1) Checks if aMax.X < bMin.X or aMin.X > bMax.X. If false, return instantly -  it means there's no collision in 3D space.<br>
/// (2) Checks if aMax.Y < bMin.Y or aMin.Y > bMax.Y. If false, return instantly -  it means there's no collision in 3D space.<br>
/// (3) Checks if aMax.Z < bMin.Z or aMin.Z > bMax.Z. If false, return instantly -  it means there's no collision in 3D space.<br>
/// (4) If all of the above are true, then every interval intersects, meaning there is a collision - function returns true.
/// </summary>
/// <param name="aMin"></param>
/// <param name="aMax"></param>
/// <param name="bMin"></param>
/// <param name="bMax"></param>
/// <returns></returns>
bool PWMathTools::axisIntervalTest(const Vect& aMin, const Vect& aMax, const Vect& bMin, const Vect& bMax)
{
	//basic idea: if a's max < b's min or b's max < a's min, there's no collision 
	if (aMax.X() < bMin.X() || aMin.X() > bMax.X()) return false;
	if (aMax.Y() < bMin.Y() || aMin.Y() > bMax.Y()) return false;
	if (aMax.Z() < bMin.Z() || aMin.Z() > bMax.Z()) return false;

	return true; //if the code has made it this far, every interval intersects. collision!
}

/// <summary>
/// \ingroup Math PWMathTools Collision CollisionVolumeBSphere CollisionVolumeAABB CollisionVolumeOBB
/// NOTE: This is NOT a replacement for vector.normalize(). It recreates this formula:<br>
/// axis * (1.0f / sqrtf(aLen))<br>
/// Which is used in OBB collisions as part of the greater formula.<br> 
/// Normalizes the given vector by doing the following:<br>
/// (1) Gets the length of the vector, verifying that it is not trivially close to zero.<br>
/// (2) Returns a vector consiting of the original XYZ values divided by the length.
/// </summary>
/// <param name="a"></param>
/// <returns></returns>
Vect PWMathTools::normalizeVect(const Vect& a)
{
	float length = a.mag();
	if (length < FLT_EPSILON) return Vect(0, 0, 0); //if we are CLOSE to (0,0,0), bail before we divide by 0
	return Vect(a.X() / length, a.Y() / length, a.Z() / length);
}

/// <summary>
/// \ingroup Math PWMathTools Collision CollisionVolumeBSphere CollisionVolumeAABB CollisionVolumeOBB
/// Gets the projection of vectors A and B with the following formula: A * B / ||B||<br> 
/// It does this by doing the following:<br>
/// (1) Gets the length of vector B.<br>
/// (2) Returns 0.0f if B's length is trivially close to 0.<br>
/// (3) If not, returns the dot product of A & B divided by the length of B.
/// </summary>
/// <param name="_a"></param>
/// <param name="_b"></param>
/// <returns></returns>
float PWMathTools::projectionLength(const Vect& _a, const Vect& _b)
{
	//Formula: (* is dot product)
	//
	// _a * _b
	//----------
	// ||_b||
	//
	float bLen = _b.mag();

	//since we're dividing, let's make sure its NOT by 0
	if (bLen == 0.0f) return 0.0f;

	return (_a.dot(_b) / bLen);

	//return ((_a, _b) / bLen);
}

/// <summary>
/// \ingroup Math PWMathTools Collision CollisionVolumeBSphere CollisionVolumeAABB CollisionVolumeOBB
/// Gets the projection of vectors A and B with the following formula: (A * B / B * B) * B<br> 
/// It does this by doing the following:<br>
/// (1) Makes sure that B is not too trivially close to 0 to avoid division by 0, returning Vect(0,0,0) if it is.<br>
/// (2) Gets the top by doing the dot product of A & B.<br>
/// (3) Gets the bottom by doing the dot product of B & B.<br>
/// (4) Divides top / bottom.
/// (5) Returns the value from step 4 multiplied by B.
/// </summary>
/// <param name="_a"></param>
/// <param name="_b"></param>
/// <returns></returns>
Vect PWMathTools::vectProjection(const Vect& _a, const Vect& _b)
{
	//Formula: (* is dot product)
	//
	// _a * _b
	//----------  *  _b
	// _b * _b
	//
	if (_b.magSqr() < FLT_EPSILON) return Vect(0, 0, 0); //if we are CLOSE to (0,0,0), bail before we divide by 0
	float top = _a.dot(_b);
	float bottom = _b.dot(_b);
	float divided = top / bottom;

	return divided * _b;
}

/// <summary>
/// \ingroup Terrain TerrainClass Math PWMathTools Collision
/// Returns the pixel index of a specific terrain cell given its I & J coordinates plus the width of the Terrain.<br>
/// Does so with the formula i + j * width.
/// </summary>
/// <param name="i"></param>
/// <param name="j"></param>
/// <param name="width"></param>
/// <returns></returns>
int PWMathTools::getPixelIndex(int i, int j, int width)
{
	return i + j * width;
}

/// <summary>
/// \ingroup Terrain TerrainClass Math PWMathTools Collision
/// Returns the vertex index of a specific terrain cell given its I & J coordinates plus the width of the Terrain.<br>
/// Does so with the formula i + j * width.
/// </summary>
/// <param name="i"></param>
/// <param name="j"></param>
/// <param name="width"></param>
/// <returns></returns>
int PWMathTools::getVertexIndex(int i, int j, int width)
{
	return i + j * width;
}

/// <summary>
/// \ingroup Terrain TerrainClass Math PWMathTools Collision
/// Gets the Triangle index of a specific terrain cell given its I & J coordinates plus the width of the Terrain.<br>
/// Does so with the formula 2 * (i + j * (width - 1)).
/// </summary>
/// <param name="i"></param>
/// <param name="j"></param>
/// <param name="width"></param>
/// <returns></returns>
int PWMathTools::getTriIndex(int i, int j, int width)
{
	return 2 * (i + j * (width - 1));
}

/// <summary>
/// \ingroup Terrain TerrainClass Math PWMathTools Collision
/// Gets the Cell index of a specific terrain cell given I & J coordinates plus the width of the Terrain.<br>
/// Does so with the formula j * (width - 1) + i.
/// </summary>
/// <param name="i"></param>
/// <param name="j"></param>
/// <param name="width"></param>
/// <returns></returns>
int PWMathTools::getCellIndex(int i, int j, int width)
{
	return j * (width - 1) + i;
}

/// <summary>
/// \ingroup Math PWMathTools Collision CollisionVolume
/// The intersection function of PWMathTools that allows CollisionVolumes to accept intersection regardless of type.
/// </summary>
/// <param name="_a"></param>
/// <param name="_b"></param>
/// <returns></returns>
bool PWMathTools::Intersect(const CollisionVolume& _a, const CollisionVolume& _b)
{
	return _a.IntersectAccept(_b);
}
