//TerrainObjectManager
//MM 2026

#ifndef _TerrainObjectManager
#define _TerrainObjectManager

//we need these
#include <map>
class TerrainClass;

class TerrainObjectManager
{
private:
	static TerrainObjectManager* ptrInstance; //our instance

	TerrainObjectManager(); // this is private
	TerrainObjectManager(const TerrainObjectManager&) = delete; // don't need an copy constructor for this one
	TerrainObjectManager& operator=(const TerrainObjectManager&) = delete; // don't need an assignment either
	~TerrainObjectManager() = default;

	static TerrainObjectManager& Instance() //our access reference
	{
		if (ptrInstance == nullptr)
			ptrInstance = new TerrainObjectManager();
		return *ptrInstance;
	};

	//NEW: this one doesn't have a public because user doesn't access it
	//void loadDefaultShaders();

	//default keys too:
	//static const std::string TitanAssetKey_SpriteShader;

	void privLoadTerrain(const std::string& key, const std::string& path, float sideLen, float _maxHeight, float _yPos, const std::string _texture, float _u, float _v);
	TerrainClass* privGetTerrainObject(const std::string& key);
	const std::string defaultHeightMapPath;
	std::map<std::string, TerrainClass*> terrainMap;

public:

	static void loadTerrain(const std::string& key, const std::string& path, float sideLen, float _maxHeight, float _yPos, const std::string _texture, float _u, float _v) { Instance().privLoadTerrain(key, path, sideLen, _maxHeight, _yPos, _texture, _u, _v); }
	static TerrainClass* getTerrainObj(const std::string& key) { return Instance().privGetTerrainObject(key); }

	static void Delete();
};


#endif _TerrainObjectManager