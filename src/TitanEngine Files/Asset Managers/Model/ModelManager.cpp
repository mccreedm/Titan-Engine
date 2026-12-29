// ModelManager
// mm 2026

#include "ModelManager.h"
#include "Model.h"
#include <iostream>

//statics - same names as the actual strings for simplicity
const std::string ModelManager::TitanAssetKey_SphereModel = "TitanAssetKey_SphereModel";
const std::string ModelManager::TitanAssetKey_CubeModel = "TitanAssetKey_CubeModel";
const std::string ModelManager::TitanAssetKey_SpriteModel = "TitanAssetKey_SpriteModel";

ModelManager* ModelManager::ptrInstance = nullptr; //important for singletons, initialize to nullptr

ModelManager::ModelManager()
	:defaultModelPath("../Assets/Models/")
{
	loadDefaultModels();
}

/// <summary>
/// This function is NOT accessed by the user - the only place is accessed is in the above constructor.
/// </summary>
void ModelManager::loadDefaultModels()
{
	modelMap[TitanAssetKey_SphereModel] = new Model(Model::PreMadeModels::UnitSphere);
	modelMap[TitanAssetKey_CubeModel] = new Model(Model::PreMadeModels::UnitBox_WF);
	modelMap[TitanAssetKey_SpriteModel] = new Model(Model::PreMadeModels::UnitSquareXY);
}

/// <summary>
/// This function is accessed through the loadTexture wrapper. It loads a model into the map under a specified key, while making sure that we're not double loading.
/// </summary>
void ModelManager::privLoadModel(const std::string& key, const std::string& path)
{
	std::map<std::string, Model*>::iterator it = modelMap.find(key); //search @ key pos to find model
	//case 1: model already loaded
	if (it != modelMap.end())
	{

		throw std::invalid_argument("Model already loaded: " + key);
		return;
	}
	else
	{
		//case 2: create new model and insert into map
		modelMap[key] = new Model((defaultModelPath + path).c_str());
	}
}

/// <summary>
/// This function is accessed through the loadModel wrapper. It creates a new plane model
/// with the specified area and UV values into the map under a specified key, while making sure that we're not double loading.
/// </summary>
void ModelManager::privLoadModel(const std::string& key, int area, int u, int v)
{
	std::map<std::string, Model*>::iterator it = modelMap.find(key); //search @ key pos to find model
	//case 1: model already loaded
	if (it != modelMap.end())
	{

		throw std::invalid_argument("Model not found: " + key);
		return;
	}
	else
	{
		//case 2: create new model and insert into map
		modelMap[key] = new Model(area, u, v);
	}
}

/// <summary>
/// This function is accessed through the loadTexture wrapper. It loads a premade model into the map under a specified key, while making sure that we're not double loading.
/// </summary>
void ModelManager::privLoadModel(const std::string& key, const Model::PreMadeModels _model)
{
	std::map<std::string, Model*>::iterator it = modelMap.find(key); //search @ key pos to find model
	//case 1: model already loaded
	if (it != modelMap.end())
	{

		throw std::invalid_argument("specified Model already loaded:" + key);
		return;
	}
	else
	{
		//case 2: create new model and insert into map
		modelMap[key] = new Model(_model);
	}
}

/// <summary>
/// This function is accessed through the getModel wrapper. It searches the map of loaded models to retrieve the model mapped under the given key.
/// </summary>
Model* ModelManager::privGetModel(const std::string& key)
{
	std::map<std::string, Model*>::iterator it = modelMap.find(key); //again, search @ key pos to find model
	//case 1: model not found
	if (it == modelMap.end())
	{
		throw std::invalid_argument("Model not found: " + key);
		return nullptr;
	}
	else
	{
		//case 2: return the second part of the map pair - the model ptr
		return it->second;
	}
}

/// <summary>
/// This function can be accessed by the user to quickly retrieve the default sphere model.
/// </summary>
Model* ModelManager::getDefSphere()
{
	return Instance().privGetModel(TitanAssetKey_SphereModel);
}

/// <summary>
/// This function can be accessed by the user to quickly retrieve the default cube model.
/// </summary>
Model* ModelManager::getDefCube()
{
	return Instance().privGetModel(TitanAssetKey_CubeModel);
}

/// <summary>
/// This function can be accessed by the user to quickly retrieve the default sprite model that is necessary to render sprites.
/// </summary>
Model* ModelManager::getDefSprite()
{
	return Instance().privGetModel(TitanAssetKey_SpriteModel);
}

void ModelManager::Delete()
{
	if (ptrInstance != nullptr)
	{
		for (std::map< std::string, Model*>::iterator it = ptrInstance->modelMap.begin(); it != ptrInstance->modelMap.end(); it++)
		{
			delete it->second;
		}
		ptrInstance->modelMap.clear();
		delete ptrInstance;
		ptrInstance = nullptr;
	}
}
