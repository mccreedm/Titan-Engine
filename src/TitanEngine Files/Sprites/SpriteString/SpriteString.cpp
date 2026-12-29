//SpriteString.cpp
//MM 2026

#include "SpriteString.h"
#include "../SpriteFont/SpriteFont.h"
#include "../../Scene/SceneManager.h"
#include "../../Scene/Scene.h"

SpriteString::SpriteString(SpriteFont* _sf, std::string s, int x, int y)
{
	Set(_sf, s, x, y);
}

SpriteString::~SpriteString()
{
	glyphs.clear();
}

/// <summary>
/// Sets the SpriteString's position only. Can be accessed by user.
/// </summary>
void SpriteString::Set(int x, int y)
{
	posX = x;
	posY = y;
}

/// <summary>
/// Sets the SpriteString's position as well as the font and string to be displayed. Can be accessed by user.
/// </summary>
void SpriteString::Set(SpriteFont* _sf, std::string s, int x, int y)
{
	posX = x;
	posY = y;


	glyphs.clear();

	//starting w&h
	width = 0;
	height = 0;

	int currX = posX;
	for (char c : s)
	{
		SpriteFont::Glyph* gTmp = _sf->GetGlyph(c);
		if (gTmp != nullptr) //ignore spaces
		{
			glyphs.push_back(gTmp);
		}
		//currX += spacing;
		//width = currX - posX;
	}
	width = currX - posX;

}

void SpriteString::changeTextScale(float _sX, float _sY)
{
	scaleX = _sX;
	scaleY = _sY;
}

/// <summary>
/// Should be called by user in Draw override.
/// </summary>
void SpriteString::Render()
{
	Camera* pCam2D = SceneManager::getCurrScene()->getCamManager()->getCam(CameraManager::CamType::CAMERA_2D);

	int currX = posX;

	for (Glyph* g : glyphs)
	{
		g->setScalePixel(scaleX, scaleY);
		g->setCenter((float)currX, (float)posY);
		currX += g->getWidth() * (int)scaleX + spacing;
		g->Render(pCam2D);
	}
}
