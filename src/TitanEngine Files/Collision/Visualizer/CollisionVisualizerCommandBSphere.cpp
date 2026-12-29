//CTPC.cpp
//MM 2026
#include "CollisionVisualizerBaseCommand.h"
#include "../CollisionVolume/CollisionVolumeBSphere.h"
#include "../../Math/PWMathTools.h"
#include "../Collidable.h"
#include "CollisionVisualizerCommandBSphere.h"
#include "MathEngine.h"
#include "Visualizer.h"
#include "VisualizerAttorney.h"
#include "VisualizerPool.h"

/// <summary>
/// \ingroup CollisionVisualizerCommandBSphere VisualizerCommands Collision
/// Executes the  Collision Visualizer BSphere Command by doing the following: <br>
/// (1) Sets the radii vect using the stored radius Vector.<br>
/// (2) Creates the BSphere's world Matrix using the Vector provided by Step 1 as scale and the stored Center variable.<br>
/// (3) Requests the VisualizerAttorney to draw the BSphere using the world matrix and stored Color vect.
/// </summary>
void CollisionVisualizerCommandBSphere::Execute()
{
	//based on the one from frigate
	Vect tmp = Vect(radius, radius, radius); //truncated version of this: Vect vBSSize = pGObj_SpaceFrigateLight->getModel()->getRadius() * Vect(1, 1, 1);
	Matrix bSphereWorld = Matrix(SCALE, tmp) * Matrix(TRANS, center);
	VisualizerAttorney::Draw::ShowBSphere(bSphereWorld, color); //this is why we stored the color
}

/// <summary>
/// \ingroup CollisionVisualizerCommandBSphere VisualizerCommands Collision
/// Returns the BSphere Command to the command pool.
/// </summary>
/// <param name="_v"></param>
void CollisionVisualizerCommandBSphere::Recycle(VisualizerPool* _v)
{
	_v->returnCmd(this);
}

/// <summary>
/// \ingroup CollisionVisualizerCommandBSphere VisualizerCommands Collision
/// Sets the values used in calculations later using the provided Vectors and radius float.
/// </summary>
/// <param name="cent"></param>
/// <param name="rad"></param>
/// <param name="_col"></param>
void CollisionVisualizerCommandBSphere::Initialize(const Vect& cent, float rad, const Vect& _col)
{
	center = cent;
	radius = rad;
	color = _col; //need to store because execute
}
