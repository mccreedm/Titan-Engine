// GameInitialize.cpp
// MM 2026

#include "../Titan.h"
#include "../Asset Managers/Shaders/ShaderManager.h"
#include "../Asset Managers/Textures/TextureManager.h"
#include "../Asset Managers/Model/ModelManager.h"
#include "../Scene/SceneManager.h"

#include "../../User Code/CodeDemoScene/SceneDemo.h"
#include "../Audio Library/AudioManager.h"

/// <summary>
/// Used by the user to do the initialization necessities i.e. changing Screen Size and setting background color. See MainEngineTutorial .
/// </summary>
void Titan::GameInitialize()
{
	// Game Window Device setup
	this->setWindowName("TitanEngine");
	this->SetClearColor(0.4f, 0.7f, 1.0f, 1.0f);
	RECT rc;
	GetWindowRect(GetDesktopWindow(), &rc);
	this->setWidthHeight((rc.right - rc.left) / 2, (rc.bottom - rc.top) / 2);  // 1/4 of the screen
	//this->setWidthHeight(800, 600);  // set dimension directly
}

