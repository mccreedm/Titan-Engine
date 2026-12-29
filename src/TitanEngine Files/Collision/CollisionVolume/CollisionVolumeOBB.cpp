//CVOBB.h
//MM 2026

#include "CollisionVolumeOBB.h"
#include "../../Math/PWMathTools.h"
#include "../Visualizer/VisualizerAttorney.h"

/// <summary>
/// \ingroup CollisionVolumeOBB CollisionVolume
/// (1) Calculates the half diagonals ONLY ONCE using the max/min points from the provided model, setting a flag to prevent recalculation.<br>
/// (2) Finds the model's center and puts it into world space.<br>
/// (3) Using the provided matrix, gets the unit vectors and updated Scale Factor Squared vector using their magnitude squared.
/// </summary>
/// <param name="_mod"></param>
/// <param name="_mat"></param>
void CollisionVolumeOBB::ComputeData(Model* _mod, const Matrix& _mat)
{
	world = _mat;

	//since we only want to calculate half diagonals once
	if (isInitialized == false)
	{
		//get min and max (temps)
		min = _mod->getMinAABB();
		max = _mod->getMaxAABB();

		halfDiag = 0.5f * (max - min);

		isInitialized = true;
	}

	//now we can find the center:
	Vect modelCenter = min + halfDiag;
	worldCenter = modelCenter * _mat;

	//get the unit vectors
	Vect xAxis = _mat.get(ROW_0);
	Vect yAxis = _mat.get(ROW_1);
	Vect zAxis = _mat.get(ROW_2);

	//square them
	scaleFactorSquared.set(xAxis.magSqr(), yAxis.magSqr(), zAxis.magSqr());
}

/// <summary>
/// \ingroup CollisionVolumeOBB CollisionVolume
/// Accepts intersection and triggers the other CollisionVolume's intersection visit function.
/// </summary> 
/// <param name="other"></param>
/// <returns></returns>
bool CollisionVolumeOBB::IntersectAccept(const CollisionVolume& other) const
{
	return other.IntersectVisit(*this);
}

/// <summary>
/// \ingroup CollisionVolumeOBB CollisionVolume
/// Accepts intersection and triggers the other CollisionVolumeOBB's intersection visit function.
/// </summary> 
/// <param name="other"></param>
/// <returns></returns>
bool CollisionVolumeOBB::IntersectVisit(const CollisionVolumeOBB& other) const
{
	return PWMathTools::Intersect(*this, other);
}

/// <summary>
/// \ingroup CollisionVolumeOBB CollisionVolume
/// Accepts intersection and triggers the other CollisionVolumeAABB's intersection visit function.
/// </summary> 
/// <param name="other"></param>
/// <returns></returns>
bool CollisionVolumeOBB::IntersectVisit(const CollisionVolumeAABB& other) const
{
	return PWMathTools::Intersect(*this, other);
}

/// <summary>
/// \ingroup CollisionVolumeOBB CollisionVolume
/// Accepts intersection and triggers the other CollisionVolumeBSphere's intersection visit function.
/// </summary> 
/// <param name="other"></param>
/// <returns></returns>
bool CollisionVolumeOBB::IntersectVisit(const CollisionVolumeBSphere& other) const
{
	return PWMathTools::Intersect(*this, other);
}

/// <summary>
/// \ingroup CollisionVolumeOBB CollisionVolume
/// Calls the Visualizer (through attorney) to show the OBB of this volume by submitting a command.<br>
/// Uses a color Vector as a parameter.
/// </summary>
/// <param name="col"></param>
void CollisionVolumeOBB::DebugView(const Vect& col) const
{
	VisualizerAttorney::Submit::SubmitOBBCommand(*this, col);
}
