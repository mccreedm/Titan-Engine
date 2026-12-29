//CVAABB.h
//MM 2026

#include "CollisionVolumeAABB.h"
#include "../../Math/PWMathTools.h"
#include "../Visualizer/VisualizerAttorney.h"

/// <summary>
/// \ingroup CollisionVolumeAABB CollisionVolume
/// (1) Retrieves Vector list and number of Vectors from the provided model.<br>
/// (2) Starting at index zero, checks to see if we've found a new minimum and maximum with the current points.<br>
/// (3) Calculates the center and half diagonal values using the min/max points and stores them.<br>
/// (4) Finally, gets the unit vectors from the provided matrix, finds their magnitude squared, and stores that scale factor squared.
/// </summary>
/// <param name="_mod"></param>
/// <param name="_mat"></param>
void CollisionVolumeAABB::ComputeData(Model* _mod, const Matrix& _mat)
{
	Vect* vTmp = _mod->getVectList();
	int vLength = _mod->getVectNum();

	//lets start both at the first index here - scaling them too
	min = vTmp[0] * _mat;
	max = vTmp[0] * _mat;

	for (int i = 1; i < vLength; i++)
	{
		Vect currVect = vTmp[i] * _mat;

		//first we'll check to see if we've hit a new minimum...
		if (currVect.X() < min.X()) min.X() = currVect.X();
		if (currVect.Y() < min.Y()) min.Y() = currVect.Y();
		if (currVect.Z() < min.Z()) min.Z() = currVect.Z();
												
		//...and then a new maximum as well
		if (currVect.X() > max.X()) max.X() = currVect.X();
		if (currVect.Y() > max.Y()) max.Y() = currVect.Y();
		if (currVect.Z() > max.Z()) max.Z() = currVect.Z();
	}

	halfDiag = 0.5f * (max - min);

	//now we can find the center - we do NOT need to put it back to world space, it's already THERE!!!!! see above lines where min/max are initialized
	worldCenter = (min + halfDiag);

	//get the unit vectors
	Vect xAxis = _mat.get(ROW_0);
	Vect yAxis = _mat.get(ROW_1);
	Vect zAxis = _mat.get(ROW_2);

	//square them
	scaleFactorSquared.set(xAxis.magSqr(), yAxis.magSqr(), zAxis.magSqr());
}

/// <summary>
/// \ingroup CollisionVolumeAABB CollisionVolume
/// Accepts intersection and triggers the other CollisionVolume's intersection visit function.
/// </summary> 
/// <param name="other"></param>
/// <returns></returns>
bool CollisionVolumeAABB::IntersectAccept(const CollisionVolume& other) const
{
	return other.IntersectVisit(*this);
}

/// <summary>
/// \ingroup CollisionVolumeAABB CollisionVolume
/// Accepts intersection and triggers the other CollisionVolumeAABB's intersection visit function.
/// </summary> 
/// <param name="other"></param>
/// <returns></returns>
bool CollisionVolumeAABB::IntersectVisit(const CollisionVolumeAABB& other) const
{
	return PWMathTools::Intersect(*this, other);
}

/// <summary>
/// \ingroup CollisionVolumeAABB CollisionVolume
/// Accepts intersection and triggers the other CollisionVolumeBSphere's intersection visit function.
/// </summary> 
/// <param name="other"></param>
/// <returns></returns>
bool CollisionVolumeAABB::IntersectVisit(const CollisionVolumeBSphere& other) const
{
	return PWMathTools::Intersect(*this, other);
}

/// <summary>
/// \ingroup CollisionVolumeAABB CollisionVolume
/// Accepts intersection and triggers the other CollisionVolumeOBB's intersection visit function.
/// </summary> 
/// <param name="other"></param>
/// <returns></returns>
bool CollisionVolumeAABB::IntersectVisit(const CollisionVolumeOBB& other) const
{
	return PWMathTools::Intersect(*this, other);
}

/// <summary>
/// \ingroup CollisionVolumeAABB CollisionVolume
/// Calls the Visualizer (through attorney) to show the AABB of this volume by submitting a command.<br>
/// Uses a color Vector as a parameter.
/// </summary>
/// <param name="col"></param>
void CollisionVolumeAABB::DebugView(const Vect& col) const
{
	VisualizerAttorney::Submit::SubmitAABBCommand(*this, col);
}

/// <summary>
/// \ingroup CollisionVolumeAABB CollisionVolume
/// Sets the minimum and maximum point using Vectors.
/// </summary>
/// <param name="_min"></param>
/// <param name="_max"></param>
void CollisionVolumeAABB::setMinMax(Vect& _min, Vect& _max)
{
	min = _min;
	max = _max;
}
