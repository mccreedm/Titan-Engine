// TerrainObjectManager
// mm 2026

#include "TerrainObjectManager.h"
#include "TerrainClass.h"
#include <iostream>

TerrainObjectManager* TerrainObjectManager::ptrInstance = nullptr; //important for singletons, initialize to nullptr

/// <summary>
/// \ingroup TerrainObjectManager TerrainClass Terrain
/// Assigns the heightmap path.
/// </summary>
TerrainObjectManager::TerrainObjectManager()
	:defaultHeightMapPath("../Assets/HeightMaps/")
{
}

/// <summary>
/// \ingroup TerrainObjectManager TerrainClass Terrain
/// This function is accessed through the loadTerrain wrapper. It loads a terrain into the map under a specified key, while making sure that we're not double loading.
/// </summary>
void TerrainObjectManager::privLoadTerrain(const std::string& key, const std::string& path, float sideLen, float _maxHeight, float _yPos, const std::string _texture, float _u, float _v)
{
	std::map<std::string, TerrainClass*>::iterator it = terrainMap.find(key); //search @ key pos to find shader
	//case 1: shader already loaded
	if (it != terrainMap.end())
	{
		throw std::invalid_argument("Terrain already loaded: " + key);
		return;
	}
	else
	{
		//case 2: create new shader and insert into map
		terrainMap[key] = new TerrainClass((defaultHeightMapPath + path).c_str(), sideLen, _maxHeight, _yPos, _texture, _u, _v);
	}
}


/// <summary>
/// \ingroup TerrainObjectManager TerrainClass Terrain
/// This function is accessed through the getTerrainObj wrapper. It searches the map of loaded shaders to retrieve the shader mapped under the given key.
/// </summary>
TerrainClass* TerrainObjectManager::privGetTerrainObject(const std::string& key)
{
	std::map<std::string, TerrainClass*>::iterator it = terrainMap.find(key); //again, search @ key pos to find shader
	//case 1: shader not found
	if (it == terrainMap.end())
	{
		throw std::invalid_argument("Terrain not found: " + key);
		return nullptr;
	}
	else
	{
		//case 2: return the second part of the map pair - the shader ptr
		return it->second;
	}
}
/// <summary>
/// \ingroup TerrainObjectManager TerrainClass Terrain
/// Deletes the current terrains.
/// </summary>
void TerrainObjectManager::Delete()
{
	if (ptrInstance != nullptr)
	{
		for (std::map< std::string, TerrainClass*>::iterator it = ptrInstance->terrainMap.begin(); it != ptrInstance->terrainMap.end(); it++)
		{
			if (it->second != nullptr)
			{
				if (it->second->isTerrainRegistered())
				{
					it->second->SubmitDrawDeregistration();
				}
				delete it->second;
			}
		}
		ptrInstance->terrainMap.clear();
		delete ptrInstance;
		ptrInstance = nullptr;
	}
}
