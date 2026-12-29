//Visualizer.h
//MM 2026

#ifndef _Visualizer
#define _Visualizer

#include "Model.h"
#include "MathEngine.h"
#include "Colors.h"
#include <list>
class GraphicsObject_WireframeConstantColor;
class CollisionVolume;
class CollisionVolumeBSphere;
class CollisionVolumeAABB;
class CollisionVolumeOBB;
class CollisionVisualizerBaseCommand;
class CollisionVisualizerCommandBSphere;
class CollisionVisualizerCommandAABB;
class CollisionVisualizerCommandOBB;
class VisualizerPool;
class Visualizer
{
private:
	static Visualizer* ptrInstance; //our instance

	Visualizer(); // this is private
	Visualizer(const Visualizer&) = delete; // don't need an copy constructor for this one
	Visualizer& operator=(const Visualizer&) = delete; // don't need an assignment either
	~Visualizer() = default;

	static Visualizer& Instance() //our access reference
	{
		if (ptrInstance == nullptr)
			ptrInstance = new Visualizer();
		return *ptrInstance;
	};

	static Vect DEFAULT_COLOR;
	GraphicsObject_WireframeConstantColor* WFUnitSphere;
	GraphicsObject_WireframeConstantColor* WFUnitCube;

	void privSubmitBSCommand(const CollisionVolumeBSphere& _s, const Vect& col = DEFAULT_COLOR);
	void privSubmitAABBCommand(const CollisionVolumeAABB& _a, const Vect& col = DEFAULT_COLOR);
	void privSubmitOBBCommand(const CollisionVolumeOBB& _o, const Vect& col = DEFAULT_COLOR);

	using CommandList = std::list<CollisionVisualizerBaseCommand*>;
	CommandList renderList;

	VisualizerPool* vPool;

	friend class VisualizerAttorney;
	void VisualizeAll();
	static void Delete();
	void showBSphere(Matrix& s, const Vect& col);
	void showAABB(Matrix& s, const Vect& col);
	void showOBB(Matrix& s, const Vect& col);

public:
	//static void SubmitBSCommand(const CollisionVolumeBSphere& _s, const Vect& _col = DEFAULT_COLOR) { return Instance().privSubmitBSCommand(_s, _col); }
	//static void SubmitAABBCommand(const CollisionVolumeAABB& _a, const Vect& _col = DEFAULT_COLOR) { return Instance().privSubmitAABBCommand(_a, _col); }
	static void ShowCollisionVolume(const CollisionVolume& _c, const Vect& _col = DEFAULT_COLOR);

};
#endif _Visualizer