//ScreenLog.cpp
//MM 2026

#include "ScreenLog.h"
#include "../Sprites/SpriteString/SpriteString.h"
#include "../Sprites/SpriteFont/SpriteFontManager.h"
#include "../Scene/SceneManager.h"
#include "../Scene/Scene.h"

ScreenLog* ScreenLog::ptrInstance = nullptr; //important for singletons, initialize to nullptr
char ScreenLog::DebugBuff[256];

ScreenLog::ScreenLog()
{
	sFont = SpriteFontManager::getDefaultSpriteFont();
	Camera* pCamTmp = SceneManager::getCurrScene()->getCamManager()->getCam(CameraManager::CamType::CAMERA_2D);
	float cWidth = (float)pCamTmp->getScreenWidth();
	float cHeight = (float)pCamTmp->getScreenHeight();
	anchorX = (int)-cWidth / 2 + 50;
	anchorY = (int)-cHeight / 2 + 50;
}

/// <summary>
/// Add to ScreenLog. Will appear at the top of the screen.
/// </summary>
/// <param name="A"></param>
/// <param name=""></param>
void ScreenLog::Add(char* A, ...)
{
	va_list args;

	va_start(args, A);
	vsprintf_s(DebugBuff, A, args);
	va_end(args);

	std::string s(DebugBuff);
	Instance().messages.push_back(s);
}

/// <summary>
/// Render all strings to the screen in order with y = 20 spacing in between.
/// </summary>
void ScreenLog::Render()
{
	int y = anchorY;

	for (std::string& msg : messages)
	{
		SpriteString* nString = new SpriteString(sFont, msg, anchorX, y);
		nString->changeTextScale(0.5f, 0.5f);
		nString->changeSpacing(15);
		nString->Render();
		delete nString;
		y += 20;
	}
}

void ScreenLog::Delete()
{
	if (ptrInstance != nullptr)
	{
		delete ptrInstance;
		ptrInstance = nullptr;
	}
}