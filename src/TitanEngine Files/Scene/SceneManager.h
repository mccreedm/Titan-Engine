//SceneManager
//MM 2026

#ifndef _SceneManager
#define _SceneManager

//we need this of course
class Scene;
class Camera;
class SceneChangeBase;
class SceneChangeStrategy;
class SceneChangeNullStrategy;

class SceneManager
{
private:
	static SceneManager* ptrInstance; //our instance

	SceneManager(); // this is private
	SceneManager(const SceneManager&) = delete; // don't need an copy constructor for this one
	SceneManager& operator=(const SceneManager&) = delete; // don't need an assignment either
	virtual ~SceneManager() = default;

	static SceneManager& Instance() //our access reference
	{
		if (ptrInstance == nullptr)
			ptrInstance = new SceneManager();
		return *ptrInstance;
	};

	Scene* currScene;
	SceneChangeBase* activeStrat;
	SceneChangeStrategy* sceneChangeStrat;
	SceneChangeNullStrategy* sceneChangeNull;

	Scene* privGetCurrScene() { return currScene; }
	void privSetStartScene(Scene* _s);
	void privSetNextScene(Scene* _nS);
	void privChangeScene(Scene* _nS);

	friend class SceneManagerAttorney;
	void Update();
	void Draw();
	void InitStartScene();
	static void Delete();

public:
	static Scene* getCurrScene() { return Instance().privGetCurrScene(); }
	static void SetStartScene(Scene* _s) { Instance().privSetStartScene(_s); }
	static void SetNextScene(Scene* _nS) { Instance().privSetNextScene(_nS); }
	static void changeScene(Scene* _nS) { Instance().privChangeScene(_nS); }
};


#endif// _SceneManager