//SpriteFontManager
//MM 2026

#ifndef _SpriteFontManager
#define _SpriteFontManager

//we need these
#include <map>
#include "SpriteFont.h"
#include "Texture.h"
#include "Rect.h"

class SpriteFontManager
{
private:
	static SpriteFontManager* ptrInstance; //our instance

	SpriteFontManager(); // this is private
	SpriteFontManager(const SpriteFontManager&) = delete; // don't need an copy constructor for this one
	SpriteFontManager& operator=(const SpriteFontManager&) = delete; // don't need an assignment either
	~SpriteFontManager() = default;

	static SpriteFontManager& Instance() //our access reference
	{
		if (ptrInstance == nullptr)
			ptrInstance = new SpriteFontManager();
		return *ptrInstance;
	};

	//This one doesn't have a public because user doesn't access it
	void loadDefaultFonts();

	//default keys too:
	static const std::string DEF_SPRITE_FONT;

	void privLoadSF(const std::string& key, const std::string& path);
	SpriteFont* privGetSF(const std::string& key);

	const std::string defaultSpriteFontPath;
	std::map<std::string, SpriteFont*> spriteFontMap;

public:

	//..and three seperate public load methods.
	static void loadSpriteFont(const std::string& key, const std::string& path) { Instance().privLoadSF(key, path); }
	static SpriteFont* getSpriteFont(const std::string& key) { return Instance().privGetSF(key); }
	static void Delete();

	//get our defaults
	static SpriteFont* getDefaultSpriteFont();
};


#endif _SpriteFontManager