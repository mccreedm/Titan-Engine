// ShaderManager
// mm 2026

#include "ShaderManager.h"
#include "ShaderObject.h"
#include <iostream>

//statics - same names as the actual strings for simplicity
const std::string ShaderManager::TitanAssetKey_SpriteShader = "spriteRender";

ShaderManager* ShaderManager::ptrInstance = nullptr; //important for singletons, initialize to nullptr

ShaderManager::ShaderManager()
:defaultShaderPath("../Assets/Shaders/")
{
	loadDefaultShaders();
}

/// <summary>
/// This function is NOT accessed by the user - the only place is accessed is in the above constructor.
/// </summary>
void ShaderManager::loadDefaultShaders()
{
	shaderMap[TitanAssetKey_SpriteShader] = new ShaderObject((defaultShaderPath + TitanAssetKey_SpriteShader).c_str());
}

/// <summary>
/// This function is accessed through the loadShaders wrapper. It loads a shader into the map under a specified key, while making sure that we're not double loading.
/// </summary>
void ShaderManager::privLoadShaders(const std::string& key, const std::string& path)
{
	std::map<std::string, ShaderObject*>::iterator it = shaderMap.find(key); //search @ key pos to find shader
	//case 1: shader already loaded
	if (it != shaderMap.end())
	{
		throw std::invalid_argument("Shader already loaded: " + key);
		return;
	}
	else
	{
		//case 2: create new shader and insert into map
		shaderMap[key] = new ShaderObject((defaultShaderPath + path).c_str());
	}
}

/// <summary>
/// This function is accessed through the getShaderObj wrapper. It searches the map of loaded shaders to retrieve the shader mapped under the given key.
/// </summary>
ShaderObject* ShaderManager::privGetShaderObj(const std::string& key)
{
	std::map<std::string, ShaderObject*>::iterator it = shaderMap.find(key); //again, search @ key pos to find shader
	//case 1: shader not found
	if (it == shaderMap.end())
	{
		throw std::invalid_argument("Shader not found: " + key);
		return nullptr;
	}
	else
	{
		//case 2: return the second part of the map pair - the shader ptr
		return it->second;
	}
}

/// <summary>
/// This function can be accessed by the user to quickly retrieve the default shader that is necessary to render sprites.
/// </summary>
ShaderObject* ShaderManager::getDefSpriteShader()
{
	return Instance().privGetShaderObj(TitanAssetKey_SpriteShader);
}

void ShaderManager::Delete()
{
	if (ptrInstance != nullptr)
	{
		for (std::map< std::string, ShaderObject*>::iterator it = ptrInstance->shaderMap.begin(); it != ptrInstance->shaderMap.end(); it++)
		{
			delete it->second;
		}
		ptrInstance->shaderMap.clear();
		delete ptrInstance;
		ptrInstance = nullptr;
	}
}
