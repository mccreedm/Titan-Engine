//CVCAABB.h
//MM 2026
#include "CollisionVisualizerBaseCommand.h"
#include "../CollisionVolume/CollisionVolumeBSphere.h"
#include "../../Math/PWMathTools.h"
#include "../Collidable.h"
#include "CollisionVisualizerCommandAABB.h"
#include "MathEngine.h"
#include "Visualizer.h"
#include "VisualizerAttorney.h"

/// <summary>
/// \ingroup CollisionVizualizerCommandAABB VisualizerCommands Collision
/// Executes the Collision Visuallizer AABB Command by doing the following: <br>
/// (1) Calculates the scale and center using the stored min/max variables.<br>
/// (2) Creates the AABB's world matrix using said calculations.<br>
/// (3) Requests the VisualizerAttorney to draw the AABB using the world matrix and stored Color vect.
/// </summary>
void CollisionVisualizerCommandAABB::Execute()
{
	//based on the one from frigate
	Vect scale = max - min;
	Vect center = 0.5f * (min + max);
	Matrix aabbWorld = Matrix(SCALE, scale.X(), scale.Y(), scale.Z()) * Matrix(TRANS, center.X(), center.Y(), center.Z());
	VisualizerAttorney::Draw::ShowAABB(aabbWorld, color); //this is why we stored the color
}

/// <summary>
/// \ingroup CollisionVizualizerCommandAABB VisualizerCommands Collision
/// Returns the AABB Command to the command pool.
/// </summary>
/// <param name="_v"></param>
void CollisionVisualizerCommandAABB::Recycle(VisualizerPool* _v)
{
	_v->returnCmd(this);
}

/// <summary>
/// \ingroup CollisionVizualizerCommandAABB VisualizerCommands Collision
/// Sets the values used in calculations later using the provided Vectors.
/// </summary>
/// <param name="_min"></param>
/// <param name="_max"></param>
/// <param name="_col"></param>
void CollisionVisualizerCommandAABB::Initialize(const Vect& _min, const Vect& _max, const Vect& _col)
{
	min = _min;
	max = _max;
	color = _col; //need to store because execute
}
