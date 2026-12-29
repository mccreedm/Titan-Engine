//ImageManager
//MM 2026

#ifndef _ImageManager
#define _ImageManager

//we need these
#include <map>
#include "Image.h"
#include "Texture.h"
#include "Rect.h"

class ImageManager
{
private:
	static ImageManager* ptrInstance; //our instance

	ImageManager(); // this is private
	ImageManager(const ImageManager&) = delete; // don't need an copy constructor for this one
	ImageManager& operator=(const ImageManager&) = delete; // don't need an assignment either
	~ImageManager() = default;

	static ImageManager& Instance() //our access reference
	{
		if (ptrInstance == nullptr)
			ptrInstance = new ImageManager();
		return *ptrInstance;
	};

	//This one doesn't have a public because user doesn't access it
	void loadDefaultImages();

	//default keys too:
	static const std::string DEF_SPRITE_IMAGE;

	void privLoadImage(const std::string& key, Texture* _tex);
	void privLoadImage(const std::string& key, Texture* _tex, Rect* _r);

	Image* privGetImage(const std::string& key);

	const std::string defaultSpritePath;
	std::map<std::string, Image*> imageMap;

public:

	//..and three seperate public load methods.
	static void loadImage(const std::string& key, Texture* _tex) { Instance().privLoadImage(key, _tex); }
	static void loadImage(const std::string& key, Texture* _tex, Rect* _r) { Instance().privLoadImage(key, _tex, _r); }

	static Image* getImage(const std::string& key) { return Instance().privGetImage(key); }
	static void Delete();

	//get our defaults
	static Image* getDefSpriteImage() { return Instance().privGetImage(DEF_SPRITE_IMAGE); }
};


#endif _ImageManager