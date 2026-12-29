//Visualizer.h
//MM 2026

#ifndef _Visualizer
#define _Visualizer

#include "Model.h"
#include "MathEngine.h"

class GraphicsObject_WireframeConstantColor;
class CollisionVolumeBSphere;
class Visualizer
{
private:
	static Visualizer* ptrInstance; //our instance

	Visualizer() = default; // this is private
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


public:
	static void Delete();
	static void VisualizeAll();
	void ShowBSphere(const CollisionVolumeBSphere& _s, const Vect& col = DEFAULT_COLOR);
};
#endif _Visualizer