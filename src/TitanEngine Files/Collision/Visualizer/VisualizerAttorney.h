//VisualizerAttorney
//MM 2026

#ifndef _VisualizerAttorney
#define _VisualizerAttorney

#include "Visualizer.h"

//class Collidable;
class VisualizerAttorney
{
public:
	class GameLoop
	{
		friend class Titan;
	private:
		static void VisualizeAll() { Visualizer::Instance().VisualizeAll(); }
		static void Delete() { Visualizer::Delete(); }
	};
	class Draw
	{
		friend class CollisionVisualizerCommandBSphere;
		friend class CollisionVisualizerCommandAABB;
		friend class CollisionVisualizerCommandOBB;
	private:
		static void ShowBSphere(Matrix& s, const Vect& col) { Visualizer::Instance().showBSphere(s, col); }
		static void ShowAABB(Matrix& s, const Vect& col) { Visualizer::Instance().showAABB(s, col); }
		static void ShowOBB(Matrix& s, const Vect& col) { Visualizer::Instance().showOBB(s, col); }
	};
	class Submit
	{
		friend class CollisionVolumeBSphere;
		friend class CollisionVolumeAABB;
		friend class CollisionVolumeOBB;
	private:
		static void SubmitBSphereCommand(const CollisionVolumeBSphere& _s, const Vect& col) { Visualizer::Instance().privSubmitBSCommand(_s, col); }
		static void SubmitAABBCommand(const CollisionVolumeAABB& _s, const Vect& col) { Visualizer::Instance().privSubmitAABBCommand(_s, col); }
		static void SubmitOBBCommand(const CollisionVolumeOBB& _s, const Vect& col) { Visualizer::Instance().privSubmitOBBCommand(_s, col); }
	};
};

#endif _CollidableAttorney
