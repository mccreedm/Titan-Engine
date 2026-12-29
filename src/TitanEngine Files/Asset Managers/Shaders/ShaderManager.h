//ShaderManager
//MM 2026

#ifndef _ShaderManager
#define _ShaderManager

//we need these
#include <map>
class ShaderObject;

class ShaderManager
{
private:
	static ShaderManager* ptrInstance; //our instance

	ShaderManager(); // this is private
	ShaderManager(const ShaderManager&) = delete; // don't need an copy constructor for this one
	ShaderManager& operator=(const ShaderManager&) = delete; // don't need an assignment either
	~ShaderManager() = default;				

	static ShaderManager& Instance() //our access reference
	{
		if (ptrInstance == nullptr)
			ptrInstance = new ShaderManager();
		return *ptrInstance;
	};

	//NEW: this one doesn't have a public because user doesn't access it
	void loadDefaultShaders();

	//default keys too:
	static const std::string TitanAssetKey_SpriteShader;

	void privLoadShaders(const std::string& key, const std::string& path);
	ShaderObject* privGetShaderObj(const std::string& key);
	const std::string defaultShaderPath;
	std::map<std::string, ShaderObject*> shaderMap;

public:

	static void loadShaders(const std::string& key, const std::string& path) { Instance().privLoadShaders(key, path); }
	static ShaderObject* getShaderObj(const std::string& key) { return Instance().privGetShaderObj(key); }

	//get our defaults
	static ShaderObject* getDefSpriteShader();

	static void Delete();
};


#endif _ShaderManager