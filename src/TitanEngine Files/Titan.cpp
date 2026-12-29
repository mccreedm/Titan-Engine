#include "AzulCore.h"
#include "Titan.h"

//managers
#include "Asset Managers/Shaders/ShaderManager.h"
#include "Asset Managers/Textures/TextureManager.h"
#include "Asset Managers/Model/ModelManager.h"
#include "Asset Managers/Images/ImageManager.h"
#include "Asset Managers/Camera/CameraManager.h"
#include "Scene/SceneManager.h"
#include "Scene/SceneManagerAttorney.h"
#include "Asset Managers/Time/TimeManager.h"
#include "DebugTools/ScreenLog.h"
#include "DebugTools/ScreenLogAttorney.h"
#include "Sprites/SpriteFont/SpriteFontManager.h"
#include "TerrainClass/TerrainObjectManager.h"
#include "./Scene/Scene.h"
#include "./Collision/Visualizer/Visualizer.h"
#include "./Collision/Visualizer/VisualizerAttorney.h"
#include "./Audio Library/AudioAttorney.h"
//#include "./Audio Library/AudioManager.h"

Titan* Titan::ptrInstance = nullptr;

//-----------------------------------------------------------------------------
// Game::Initialize()
//		Allows the engine to perform any initialization it needs to before 
//      starting to run.  This is where it can query for any required services 
//      and load any non-graphic related content. 
//-----------------------------------------------------------------------------

void Titan::Initialize()
{
	GameInitialize();
}

void Titan::LoadContent()
{
	LoadAllResources();
	SceneManagerAttorney::GameLoop::InitStartScene();
}

//-----------------------------------------------------------------------------
// Game::Update()
//      Called once per frame, update data, tranformations, etc
//      Use this function to control process order
//      Input, AI, Physics, Animation, and Graphics
//-----------------------------------------------------------------------------
void Titan::Update()
{
	//*/
	TimeManager::processTime();
	AudioAttorney::GameLoop::UpdateDefaultListener();
	SceneManagerAttorney::GameLoop::Update();
}

//-----------------------------------------------------------------------------
// Game::Draw()
//		This function is called once per frame
//	    Use this for draw graphics to the screen.
//      Only do rendering here
//-----------------------------------------------------------------------------
void Titan::Draw()
{
	SceneManagerAttorney::GameLoop::Draw();
	VisualizerAttorney::GameLoop::VisualizeAll();
	ScreenLogAttorney::GameLoop::Render();
}

//-----------------------------------------------------------------------------
// Game::UnLoadContent()
//       unload content (resources loaded above)
//       unload all content that was loaded before the Engine Loop started
//-----------------------------------------------------------------------------
void Titan::UnLoadContent()
{
	GameEnd();
	ShaderManager::Delete();
	TextureManager::Delete();
	ModelManager::Delete();
	SpriteFontManager::Delete();
	TerrainObjectManager::Delete();
	ImageManager::Delete();
	SceneManagerAttorney::GameLoop::Delete();
	TimeManager::Delete();
	VisualizerAttorney::GameLoop::Delete();
	ScreenLogAttorney::GameLoop::Delete();
	AudioAttorney::GameLoop::Delete();
}

void Titan::Terminate()
{
	if (ptrInstance != nullptr)
	{
		delete ptrInstance;
		ptrInstance = nullptr;
	}
}


