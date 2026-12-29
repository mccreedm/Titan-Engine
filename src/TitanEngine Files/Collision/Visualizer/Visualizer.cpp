//Visualizer.cpp
//MM 2026

#include "Visualizer.h"
#include "VisualizerPool.h"
#include "CollisionVisualizerCommandBSphere.h"
#include "CollisionVisualizerCommandAABB.h"
#include "CollisionVisualizerCommandOBB.h"
#include "../CollisionVolume/CollisionVolumeBSphere.h"
#include "../CollisionVolume/CollisionVolumeAABB.h"

#include "../CollisionVolume/CollisionVolumeOBB.h"


//all of these for the def of WFUnitSphere
#include "../../Asset Managers/Model/ModelManager.h"
#include "../../Asset Managers/Shaders/ShaderManager.h"
#include "../../Scene/Scene.h" //this is where the GOs come from
#include "Model.h"
#include "Colors.h"

//for rendering
#include "../../Scene/SceneManager.h"

Visualizer* Visualizer::ptrInstance = nullptr;
Vect Visualizer::DEFAULT_COLOR = Colors::Blue; //have to define up top or it'll explode

/// <summary>
/// \ingroup Visualizer Collision
/// Creates the VisualizerPool as well as the Sphere and Cube Graphics Objects used for visualization.
/// </summary>
Visualizer::Visualizer()
{
	vPool = new VisualizerPool();
	WFUnitSphere = new GraphicsObject_WireframeConstantColor(ModelManager::getModel("pBSphereTmp"), ShaderManager::getShaderObj("pShaderObject_constantColor"), DEFAULT_COLOR);
	WFUnitCube = new GraphicsObject_WireframeConstantColor(ModelManager::getDefCube(), ShaderManager::getShaderObj("pShaderObject_constantColor"), DEFAULT_COLOR);
}

/// <summary>
/// \ingroup Visualizer Collision
/// Executes all visualizer commands through the following process:<br>
/// (1) Beginning at the start of the render queue:<br>
/// (2) Executes the commands.<br>
/// (3) Recycles the command immediately to the visualizer pool.<br>
/// (4) At the end of the queue, clears the render list for safety.
/// </summary>
void Visualizer::VisualizeAll()
{
	for (CommandList::iterator it = renderList.begin(); it != renderList.end(); it++)
	{
		(*it)->Execute();
		(*it)->Recycle(vPool);
	}
	renderList.clear();
}

/// <summary>
/// \ingroup Visualizer Collision
/// Called by the Visualizer Attorney upon request from CollisionVolumeBSphere's DebugView function.
/// </summary>
/// <param name="_s"></param>
/// <param name="col"></param>
void Visualizer::privSubmitBSCommand(const CollisionVolumeBSphere& _s, const Vect& col)
{
	CollisionVisualizerCommandBSphere* tmp = vPool->getBSC();
	tmp->Initialize(_s.getCenter(), _s.getRadius(), col);
	renderList.push_back(tmp);
}

/// <summary>
/// \ingroup Visualizer Collision
/// Called by the Visualizer Attorney upon request from CollisionVolumeAABB's DebugView function.
/// </summary>
/// <param name="_a"></param>
/// <param name="col"></param>
void Visualizer::privSubmitAABBCommand(const CollisionVolumeAABB& _a, const Vect& col)
{
	CollisionVisualizerCommandAABB* tmp = vPool->getAABB();
	tmp->Initialize(_a.getMin(), _a.getMax(), col);
	renderList.push_back(tmp);
}

/// <summary>
/// \ingroup Visualizer Collision
/// Called by the Visualizer Attorney upon request from CollisionVolumeOBB's DebugView function.
/// </summary>
/// <param name="_o"></param>
/// <param name="col"></param>
void Visualizer::privSubmitOBBCommand(const CollisionVolumeOBB& _o, const Vect& col)
{
	CollisionVisualizerCommandOBB* tmp = vPool->getOBB();
	tmp->Initialize(_o.getWorld(), _o.getMin(), _o.getMax(), col);
	renderList.push_back(tmp);
}

/// <summary>
/// \ingroup Visualizer Collision
/// Renders a BSphere given a world matrix and color.<br>
/// Called by the Visualizer Attorney upon request from the CollisionVisualizerCommandBSphere.
/// </summary>
/// <param name="s"></param>
/// <param name="col"></param>
void Visualizer::showBSphere(Matrix& s, const Vect& col)
{
	WFUnitSphere->SetColor(col);
	WFUnitSphere->SetWorld(s);
	WFUnitSphere->Render(SceneManager::getCurrScene()->getCamManager()->getCam(CameraManager::CamType::CAMERA_3D));
}
/// <summary>
/// \ingroup Visualizer Collision
/// Renders an AABB given a world matrix and color.<br>
/// Called by the Visualizer Attorney upon request from the CollisionVisualizerCommandAABB.
/// </summary>
/// <param name="s"></param>
/// <param name="col"></param>
void Visualizer::showAABB(Matrix& s, const Vect& col)
{
	WFUnitCube->SetColor(col);
	WFUnitCube->SetWorld(s);
	WFUnitCube->Render(SceneManager::getCurrScene()->getCamManager()->getCam(CameraManager::CamType::CAMERA_3D));
}

/// <summary>
/// \ingroup Visualizer Collision
/// Renders an OBB given a world matrix and color.<br>
/// Called by the Visualizer Attorney upon request from the CollisionVisualizerCommandOBB.
/// </summary>
/// <param name="s"></param>
/// <param name="col"></param>
void Visualizer::showOBB(Matrix& s, const Vect& col)
{
	WFUnitCube->SetColor(col);
	WFUnitCube->SetWorld(s);
	WFUnitCube->Render(SceneManager::getCurrScene()->getCamManager()->getCam(CameraManager::CamType::CAMERA_3D));
}

/// <summary>
/// \ingroup Visualizer Collision
/// Calls the specified CollisionVolume's DebugView function.<br>
/// This is the function used by the users to SAFELY show collision volumes.
/// </summary>
/// <param name="_c"></param>
/// <param name="_col"></param>
void Visualizer::ShowCollisionVolume(const CollisionVolume& _c, const Vect& _col)
{
	_c.DebugView(_col);
}

/// <summary>
/// \ingroup Visualizer Collision
/// Deletes all data associated with the visualizer using the following process:<br>
/// (1) Makes sure that the singleton instance is valid.<br>
/// (2) Deletes visualizer pool first.<br>
/// (3) Deletes the Unit Sphere Graphic Object.<br>
/// (4) Deletes the Unit Cube Graphic Object.<br>
/// (5) Iterates through the list of commands, deleting each.<br>
/// (6) Deletes the singleton instance and sets it to nullptr.
/// </summary>
void Visualizer::Delete()
{
	if (ptrInstance != nullptr)
	{
		//have to do ptrInstance->... specifically here
		delete ptrInstance->vPool;
		delete ptrInstance->WFUnitSphere;
		delete ptrInstance->WFUnitCube;
		for (auto cmd : ptrInstance->renderList)
		{
			delete (cmd);
		}
		delete ptrInstance;
		ptrInstance = nullptr;
	}
}

