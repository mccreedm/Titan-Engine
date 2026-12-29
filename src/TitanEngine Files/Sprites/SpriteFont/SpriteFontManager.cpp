//SpriteFontManager
//MM 2026

#include "SpriteFontManager.h"
#include "SpriteFont.h"
#include <iostream>

//statics - same names as the actual strings for simplicity
const std::string SpriteFontManager::DEF_SPRITE_FONT = "defaultFont";

SpriteFontManager* SpriteFontManager::ptrInstance = nullptr; //important for singletons, initialize to nullptr

SpriteFontManager::SpriteFontManager()
	:defaultSpriteFontPath("../Assets/Sprites/SpriteFonts")
{
	loadDefaultFonts();
}

/// <summary>
/// This function is NOT accessed by the user - the only place is accessed is in the above constructor.
/// </summary>
void SpriteFontManager::loadDefaultFonts()
{
	spriteFontMap[DEF_SPRITE_FONT] = new SpriteFont("GameFont");
}

/// <summary>
/// This function is accessed through the loadSpriteFont wrapper. It loads a font into the map under a specified key, while making sure that we're not double loading.  See ImagesAndSpritesTutorial .
/// </summary>
void SpriteFontManager::privLoadSF(const std::string& key, const std::string& path)
{
	std::map<std::string, SpriteFont*>::iterator it = spriteFontMap.find(key); //search @ key pos to find SpriteFont
	//case 1: SpriteFont already loaded
	if (it != spriteFontMap.end())
	{

		throw std::invalid_argument("specified SpriteFont already loaded:" + key);
		return;
	}
	else
	{
		//case 2: create new SpriteFont and insert into map
		spriteFontMap[key] = new SpriteFont(path);
	}
}

/// <summary>
/// This function is accessed through the getSpriteFont wrapper. It searches the map of loaded fonts to retrieve the font mapped under the given key.  See ImagesAndSpritesTutorial .
/// </summary>
SpriteFont* SpriteFontManager::privGetSF(const std::string& key)
{
	std::map<std::string, SpriteFont*>::iterator it = spriteFontMap.find(key); //again, search @ key pos to find image
	//case 1: SpriteFont not found
	if (it == spriteFontMap.end())
	{
		throw std::invalid_argument("SpriteFont not found: " + key);
		return nullptr;
	}
	else
	{
		//case 2: return the second part of the map pair - the SpriteFont ptr
		return it->second;
	}
}

void SpriteFontManager::Delete()
{
	if (ptrInstance != nullptr)
	{
		for (std::map< std::string, SpriteFont*>::iterator it = ptrInstance->spriteFontMap.begin(); it != ptrInstance->spriteFontMap.end(); it++)
		{
			delete it->second;
		}
		ptrInstance->spriteFontMap.clear();
		delete ptrInstance;
		ptrInstance = nullptr;
	}
}

/// <summary>
/// This function can be accessed by the user to quickly retrieve the default sprite font preloaded into the engine. See ImagesAndSpritesTutorial .
/// </summary>
SpriteFont* SpriteFontManager::getDefaultSpriteFont()
{
	return Instance().privGetSF(DEF_SPRITE_FONT);
}
