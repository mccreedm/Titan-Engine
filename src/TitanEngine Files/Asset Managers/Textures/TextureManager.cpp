// TextureManager
// mm 2026

#include "TextureManager.h"
#include "Texture.h"
#include <iostream>

//statics - same names as the actual strings for simplicity
const std::string TextureManager::TitanAssetKey_Stitch = "stitch.tga";

TextureManager* TextureManager::ptrInstance = nullptr; //important for singletons, initialize to nullptr

TextureManager::TextureManager()
	:defaultTexturePath("../Assets/Textures/")
{
	loadDefaultTextures();
}

/// <summary>
/// This function is NOT accessed by the user - the only place is accessed is in the above constructor.
/// </summary>
void TextureManager::loadDefaultTextures()
{
	textureMap[TitanAssetKey_Stitch] = new Texture((defaultTexturePath + TitanAssetKey_Stitch).c_str());
}

/// <summary>
/// This function is accessed through the loadTexture wrapper. It loads a texture into the map under a specified key, while making sure that we're not double loading.
/// </summary>
void TextureManager::privLoadTexture(const std::string& key, const std::string& path)
{
	std::map<std::string, Texture*>::iterator it = textureMap.find(key); //search @ key pos to find texture
	//case 1: texture already loaded
	if (it != textureMap.end())
	{

		throw std::invalid_argument("Texture already loaded: " + key);
		return;
	}
	else
	{
		//case 2: create new texture and insert into map
		textureMap[key] = new Texture((defaultTexturePath + path).c_str());
	}
}

void TextureManager::privLoadTextureColor(const std::string& key, unsigned char r, unsigned char g, unsigned char b, unsigned char a)
{
	std::map<std::string, Texture*>::iterator it = textureMap.find(key); //search @ key pos to find texture
	if (it != textureMap.end())
	{

		throw std::invalid_argument("Texture already loaded: " + key);
		return;
	}
	else
	{
		//case 2: create new texture and insert into map
		textureMap[key] = new Texture(r, g, b, a);
	}
}

/// <summary>
/// This function is accessed through the getTexture wrapper. It searches the map of loaded textures to retrieve the texture mapped under the given key.
/// </summary>
Texture* TextureManager::privGetTexture(const std::string& key)
{
	std::map<std::string, Texture*>::iterator it = textureMap.find(key); //again, search @ key pos to find texture
	//case 1: texture not found
	if (it == textureMap.end())
	{
		throw std::invalid_argument("Texture not found: " + key);
		return nullptr;
	}
	else
	{
		//case 2: return the second part of the map pair - the texture ptr
		return it->second;
	}
}


void TextureManager::Delete()
{
	if (ptrInstance != nullptr)
	{
		for (std::map< std::string, Texture*>::iterator it = ptrInstance->textureMap.begin(); it != ptrInstance->textureMap.end(); it++)
		{
			delete it->second;
		}
		ptrInstance->textureMap.clear();
		delete ptrInstance;
		ptrInstance = nullptr;
	}
}

/// <summary>
/// This function can be accessed by the user to quickly retrieve the default texture that is necessary to render sprites.
/// </summary>
Texture* TextureManager::getDefSpriteTexture()
{
	return Instance().privGetTexture(TitanAssetKey_Stitch);
}

