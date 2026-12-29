//TitanSprite.cpp
//MM 2026

#include "TitanSprite.h"
#include "../Asset Managers/Model/ModelManager.h"
#include "../Asset Managers/Shaders/ShaderManager.h"
#include "../Asset Managers/Textures/TextureManager.h"
#include "../Asset Managers/Images/ImageManager.h"
#include "../../TitanEngine Files/Titan.h"

#include "../../TitanEngine Files/Scene/Scene.h"

TitanSprite::TitanSprite(std::string imgKey)
{
	nRect = new Rect();
	Image* imgTmp = ImageManager::getImage(imgKey);
	Rect* pRect = imgTmp->pImageRect;
	pGOSprite = new GraphicsObject_Sprite(ModelManager::getDefSprite(), ShaderManager::getDefSpriteShader(), imgTmp, pRect);
}

TitanSprite::~TitanSprite()
{
	delete pGOSprite;
	delete nRect;
}

/// <summary>
/// Can be accessed by user - sets the sprite's center.  See ImagesAndSpritesTutorial .
/// </summary>
void TitanSprite::setCenter(float offsetX, float offsetY)
{
	centerX = (float)Titan::GetWidth() / 2 + offsetX; //offset X from center of screen
	centerY = (float)Titan::GetHeight() / 2 + offsetY; //offset Y from center of screen
}

/// <summary>
/// Can be accessed by user - sets the sprite's on-screen position.  See ImagesAndSpritesTutorial .
/// </summary>
void TitanSprite::setPos(float x, float y)
{
	//as per the lecture - the pos of an azul sprite IS its center.
	pGOSprite->origPosX = x;
	pGOSprite->origPosY = y;
}

/// <summary>
/// Can be accessed by user - sets the sprite's scale factor rather than actual pixel value.  See ImagesAndSpritesTutorial .
/// </summary>
void TitanSprite::setScaleFactor(float _scaleX, float _scaleY)
{
	scaleX *= _scaleX;
	scaleY *= _scaleY;
}

/// <summary>
/// Can be accessed by user - sets the sprite's actual pixel size rather than factor.  See ImagesAndSpritesTutorial .
/// </summary>
void TitanSprite::setScalePixel(float width, float height)
{
	scaleX = width;
	scaleY = height;
}

/// <summary>
/// Called by the user USING A 2D CAMERA.  See ImagesAndSpritesTutorial .
/// </summary>
/// <param name="pCam2D"></param>
void TitanSprite::Render(Camera* pCam2D)
{
	Matrix spriteScale = Matrix(SCALE, scaleX, scaleY, 1.0f); //its a 2d image, z = 1
	Matrix spriteRot = Matrix(ROT_Z, angle); //2d rotation = spin
	Matrix spriteTrans = Matrix(TRANS, centerX, centerY, 0.0f); //again, 2d image, so z = 0

	Matrix world = spriteScale * spriteRot * spriteTrans;
	pGOSprite->SetWorld(world);
	pGOSprite->Render(pCam2D);
}


