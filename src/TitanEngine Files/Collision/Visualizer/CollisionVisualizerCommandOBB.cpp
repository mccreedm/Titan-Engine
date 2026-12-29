//CVCOBB.h
//MM 2026
#include "CollisionVisualizerBaseCommand.h"
#include "../CollisionVolume/CollisionVolumeBSphere.h"
#include "../../Math/PWMathTools.h"
#include "../Collidable.h"
#include "CollisionVisualizerCommandOBB.h"
#include "MathEngine.h"
#include "Visualizer.h"
#include "VisualizerAttorney.h"
#include "VisualizerPool.h"

/// <summary>
/// \ingroup CollisionVisualizerCommandOBB VisualizerCommands Collision
/// Executes the  Collision Visualizer OBB Command by doing the following: <br>
/// (1) Calculates the scale and center using the stored min/max variables.<br>
/// (2) Creates the OBB's local matrix using the said calculations.<br>
/// (3) Creates the OBB's world matrix using the stored world matrix as well as the local matrix.<br>
/// (4) Requests the VisualizerAttorney to draw the OBB using the world matrix and stored Color vect.
/// </summary>
void CollisionVisualizerCommandOBB::Execute()
{
	//based on the one from frigate
	Vect scale = max - min;
	Vect center = 0.5f * (min + max);
	Matrix obbLocal = Matrix(SCALE, scale.X(), scale.Y(), scale.Z()) * Matrix(TRANS, center.X(), center.Y(), center.Z());
	Matrix obbWorld = obbLocal * worldTF;
	VisualizerAttorney::Draw::ShowOBB(obbWorld, color); //this is why we stored the color
}

/// <summary>
/// \ingroup CollisionVisualizerCommandOBB VisualizerCommands Collision
/// Returns the OBB Command to the command pool.
/// </summary>
/// <param name="_v"></param>
void CollisionVisualizerCommandOBB::Recycle(VisualizerPool* _v)
{
	_v->returnCmd(this);
}

/// <summary>
/// \ingroup CollisionVisualizerCommandOBB VisualizerCommands Collision
/// Sets the values used in calculations later using the provided Vectors and World matrix.
/// </summary>
/// <param name="_worldTF"></param>
/// <param name="_min"></param>
/// <param name="_max"></param>
/// <param name="_col"></param>
void CollisionVisualizerCommandOBB::Initialize(const Matrix& _worldTF, const Vect& _min, const Vect& _max, const Vect& _col)
{
	worldTF = _worldTF;
	min = _min;
	max = _max;
	color = _col;
}
