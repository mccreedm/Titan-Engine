//CVBS.cpp
//MM 2026
#include "CollisionVolumeBSphere.h"
#include "../../Math/PWMathTools.h"
#include "../Visualizer/VisualizerAttorney.h"

/// <summary>
/// \ingroup CollisionVolumeBSphere CollisionVolume
/// (1) Retrieves the Center from the provided Model and scales it using the provided Matrix.<br>
/// (2) Retrieves the Radius from the provided Model and scales it using the provided Matrix.
/// </summary>
/// <param name="_mod"></param>
/// <param name="_mat"></param>
void CollisionVolumeBSphere::ComputeData(Model* _mod, const Matrix& _mat)
{
	//get data from model and use uniform scaling from mat
	Center = _mod->getCenter() * _mat;
	radius = _mod->getRadius() * _mat.get(MatrixRowType::ROW_0).mag(); //gets the first row of matrix and gets magnitude immediately.
}

/// <summary>
/// \ingroup CollisionVolumeBSphere CollisionVolume
/// Accepts intersection and triggers the other CollisionVolume's intersection visit function.
/// </summary> 
/// <param name="other"></param>
/// <returns></returns>
bool CollisionVolumeBSphere::IntersectAccept(const CollisionVolume& other) const
{
	return other.IntersectVisit(*this);
}

/// <summary>
/// \ingroup CollisionVolumeBSphere CollisionVolume
/// Accepts intersection and triggers the other CollisionVolumeBSphere's intersection visit function.
/// </summary> 
/// <param name="other"></param>
/// <returns></returns>
bool CollisionVolumeBSphere::IntersectVisit(const CollisionVolumeBSphere& other) const
{
	return PWMathTools::Intersect(*this, other);
}

/// <summary>
/// \ingroup CollisionVolumeBSphere CollisionVolume
/// Accepts intersection and triggers the other CollisionVolumeAABB's intersection visit function.
/// </summary> 
/// <param name="other"></param>
/// <returns></returns>
bool CollisionVolumeBSphere::IntersectVisit(const CollisionVolumeAABB& other) const
{
	return PWMathTools::Intersect(*this, other);
}

/// <summary>
/// \ingroup CollisionVolumeBSphere CollisionVolume
/// Accepts intersection and triggers the other CollisionVolumeOBB's intersection visit function.
/// </summary> 
/// <param name="other"></param>
/// <returns></returns>
bool CollisionVolumeBSphere::IntersectVisit(const CollisionVolumeOBB& other) const
{
	return PWMathTools::Intersect(*this, other);
}

/// <summary>
/// \ingroup CollisionVolumeAABB CollisionVolume
/// Calls the Visualizer (through attorney) to show the AABB of this volume by submitting a command.<br>
/// Uses a color Vector as a parameter.
/// </summary>
/// <param name="col"></param>
void CollisionVolumeBSphere::DebugView(const Vect& col) const
{
	VisualizerAttorney::Submit::SubmitBSphereCommand(*this, col);
}
