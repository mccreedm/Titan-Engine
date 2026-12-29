//Titan Singleton
//MM 2026

#ifndef _Titan
#define _Titan

#include "AzulCore.h"

class Titan : public Engine
{
private:
	friend class TimeAttorney;
	static Titan* ptrInstance; //our instance

	Titan() = default; // this is private
	Titan(const Titan&) = delete; // don't need an copy constructor for this one
	Titan& operator=(const Titan&) = delete; // don't need an assignment either
	~Titan() = default;

	static Titan& Instance() //our access reference
	{
		if (ptrInstance == nullptr)
			ptrInstance = new Titan();
		return *ptrInstance;
	};

	//Azul-specific methods (now made private)
	virtual void Initialize();
	virtual void LoadContent();
	virtual void Update();
	virtual void Draw();
	virtual void UnLoadContent();

	//loaders
	void LoadAllResources(); //has its own separate document, as it appeared in Centipede - I liked that organization method
	void LoadAllShaders();
	void LoadAllTextures();
	void LoadAllModels();
	void LoadAllSprites();

	//starter, ender
	void GameInitialize();
	void GameEnd();

	static float GetTime() { return Instance().GetTimeInSeconds(); }
	//Titan(const char* windowName, const int Width, const int Height);

	static void Terminate();

public:
	//run accessor
	static void Run() { Instance().run(); }

	//public setter accessors
	static void SetWindowName(const char* pWindowName) { Instance().setWindowName(pWindowName); }
	static void SetWidthHeight(int w, int h) { Instance().setWidthHeight(w, h); }
	static void setClearColor(float r, float g, float b, float a) { Instance().SetClearColor(r, g, b, a); }

	//public getter accessors
	static int GetHeight() { return Instance().getHeight(); }
	static int GetWidth() { return Instance().getWidth(); }
	
	static void TerminateEngine() { Instance().Terminate(); }

};

#endif _Titan