//TextureManager
//MM 2026

#ifndef _TextureManager
#define _TextureManager

//we need these
#include <map>
class Texture;

class TextureManager
{
private:
	static TextureManager* ptrInstance; //our instance

	TextureManager(); // this is private
	TextureManager(const TextureManager&) = delete; // don't need an copy constructor for this one
	TextureManager& operator=(const TextureManager&) = delete; // don't need an assignment either
	~TextureManager() = default;

	static TextureManager& Instance() //our access reference
	{
		if (ptrInstance == nullptr)
			ptrInstance = new TextureManager();
		return *ptrInstance;
	};

	//NEW: this one doesn't have a public because user doesn't access it
	void loadDefaultTextures();

	//default keys too:
	static const std::string TitanAssetKey_Stitch;

	void privLoadTexture(const std::string& key, const std::string& path);
	void privLoadTextureColor(const std::string& key, unsigned char r, unsigned char g, unsigned char b, unsigned char a);
	Texture* privGetTexture(const std::string& key);
	const std::string defaultTexturePath;
	std::map<std::string, Texture*> textureMap;

public:

	static void loadTexture(const std::string& key, const std::string& path) { Instance().privLoadTexture(key, path); }
	static void loadTextureColor(const std::string& key, unsigned char r, unsigned char g, unsigned char b, unsigned char a) { Instance().privLoadTextureColor(key, r, g, b, a); }
	static Texture* getTexture(const std::string& key) { return Instance().privGetTexture(key); }
	static void Delete();

	//get our defaults
	static Texture* getDefSpriteTexture();
};


#endif _TextureManager