//ModelManager
//MM 2026

#ifndef _ModelManager
#define _ModelManager

//we need these
#include <map>
#include "Model.h" //for some reason it crashes if I try to do the line below but not if I do this. I'll figure out why, but for now it works ¯\_(-_-)_/¯
//class Model;

class ModelManager
{
private:
	static ModelManager* ptrInstance; //our instance

	ModelManager(); // this is private
	ModelManager(const ModelManager&) = delete; // don't need an copy constructor for this one
	ModelManager& operator=(const ModelManager&) = delete; // don't need an assignment either
	~ModelManager() = default;

	static ModelManager& Instance() //our access reference
	{
		if (ptrInstance == nullptr)
			ptrInstance = new ModelManager();
		return *ptrInstance;
	};

	//NEW: this one doesn't have a public because user doesn't access it
	void loadDefaultModels();

	//default keys too:
	static const std::string TitanAssetKey_SphereModel;
	static const std::string TitanAssetKey_CubeModel;
	static const std::string TitanAssetKey_SpriteModel;

	//three separate private load methods...
	void privLoadModel(const std::string& key, const std::string& path); //model from file
	void privLoadModel(const std::string& key, int _area, int _u, int _v); //easy way to make a plane
	void privLoadModel(const std::string& key, const Model::PreMadeModels _model); //for premades

	Model* privGetModel(const std::string& key);
	const std::string defaultModelPath;
	std::map<std::string, Model*> modelMap;

public:

	//..and three seperate public load methods.
	static void loadModel(const std::string& key, const std::string& path) { Instance().privLoadModel(key, path); }
	static void loadModel(const std::string& key, int _area, int _u, int _v) { Instance().privLoadModel(key, _area, _u, _v); }
	static void loadModel(const std::string& key, const Model::PreMadeModels _model) { Instance().privLoadModel(key, _model); }

	//get our defaults
	static Model* getDefSphere();
	static Model* getDefCube();
	static Model* getDefSprite();


	static Model* getModel(const std::string& key) { return Instance().privGetModel(key); }
	static void Delete();
};


#endif _ModelManager