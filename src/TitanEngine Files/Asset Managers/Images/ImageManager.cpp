// ImageManager
// mm 2026

#include "ImageManager.h"
#include "../Textures/TextureManager.h"
#include "Image.h"
#include <iostream>

//statics - same names as the actual strings for simplicity
const std::string ImageManager::DEF_SPRITE_IMAGE = "default";

ImageManager* ImageManager::ptrInstance = nullptr; //important for singletons, initialize to nullptr

/// <summary>
/// \ingroup ASSETMANAGERS
/// Sets the sprite path to the proper folder and calls loadDefaultImages() to load engine necessities.
/// </summary>
ImageManager::ImageManager()
	:defaultSpritePath("../Assets/Sprites/")
{
	loadDefaultImages();
}

/// <summary>
/// \ingroup ASSETMANAGERS
/// Loads the default sprite image into the imageMap using the default sprite texture from TextureManager. Also uses a rect placed at the texture's origin.
/// </summary>
void ImageManager::loadDefaultImages()
{
	Texture* defSpriteTex = TextureManager::getDefSpriteTexture();
	imageMap[DEF_SPRITE_IMAGE] = new Image(defSpriteTex, new Rect(0.0f, 0.0f, (float)defSpriteTex->getWidth(), (float)defSpriteTex->getHeight()));
}

/// <summary>
/// \ingroup ASSETMANAGERS
/// Loads an image into the imageMap using a key and a texture. Checks to make sure the image is not already loaded, throwing an error if it is.
/// </summary>
void ImageManager::privLoadImage(const std::string& key, Texture* _tex)
{
	std::map<std::string, Image*>::iterator it = imageMap.find(key); //search @ key pos to find model
	//case 1: model already loaded
	if (it != imageMap.end())
	{

		throw std::invalid_argument("specified Image already loaded:" + key);
		return;
	}
	else
	{
		//case 2: create new model and insert into map
		imageMap[key] = new Image(_tex, new Rect(0.0f, 0.0f, (float)_tex->getWidth(), (float)_tex->getHeight()));
	}
}

/// <summary>
/// \ingroup ASSETMANAGERS
/// Loads an image into the imageMap using a key, a texture, AND a rectangle. Checks to make sure the image is not already loaded, throwing an error if it is.
/// </summary>
void ImageManager::privLoadImage(const std::string& key, Texture* _tex, Rect* _r)
{
	std::map<std::string, Image*>::iterator it = imageMap.find(key); //search @ key pos to find image
	//case 1: image already loaded
	if (it != imageMap.end())
	{

		throw std::invalid_argument("specified Image already loaded:" + key);
		return;
	}
	else
	{
		//case 2: create new image and insert into map
		imageMap[key] = new Image(_tex, _r);
	}
}

/// <summary>
/// \ingroup ASSETMANAGERS
/// Gets an image from the map using a key. Throws an error if it does not find it.
/// </summary>
Image* ImageManager::privGetImage(const std::string& key)
{
	std::map<std::string, Image*>::iterator it = imageMap.find(key); //again, search @ key pos to find image
	//case 1: image not found
	if (it == imageMap.end())
	{
		throw std::invalid_argument("Image not found: " + key);
		return nullptr;
	}
	else
	{
		//case 2: return the second part of the map pair - the image ptr
		return it->second;
	}
}

/// <summary>
/// \ingroup ASSETMANAGERS
/// Goes through the image map and deletes everything, clearing it afterwards for safety. Deletes the instance pointer as well.
/// </summary>
void ImageManager::Delete()
{
	if (ptrInstance != nullptr)
	{
		for (std::map< std::string, Image*>::iterator it = ptrInstance->imageMap.begin(); it != ptrInstance->imageMap.end(); it++)
		{
			delete it->second;
		}
		ptrInstance->imageMap.clear();
		delete ptrInstance;
		ptrInstance = nullptr;
	}
}