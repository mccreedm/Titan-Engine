//AudioManager
//MM 2026

#ifndef _AudioManager
#define _AudioManager

#include "miniaudio.h"
#include <map>
#include <Matrix.h>
#include "Music.h"
#include "SoundEffect.h"

class AudioManager
{
private:
	static AudioManager* ptrInstance; //our instance

	AudioManager();
	AudioManager(const AudioManager&) = delete; //none for now
	AudioManager& operator=(const AudioManager&) = delete;
	virtual ~AudioManager() = default;

	static AudioManager& Instance() //our access reference
	{
		if (ptrInstance == nullptr)
			ptrInstance = new AudioManager();
		return *ptrInstance;
	};

	//purpose of audiomanager is to own the ONLY engine
	static ma_engine aEngine;
	const std::string defaultFXPath;
	const std::string defaultMusicPath;

	//split into two for now
	std::map<std::string, SoundEffect*> sfxMap;
	std::map<std::string, Music*> musicMap;

	//and their methods
	void privLoadMusic(const std::string& key, const std::string& path); //model from file
	void privLoadSFX(const std::string& key, const std::string& path); //model from file

	//two getters for now
	Music* privGetMusic(const std::string& key);
	SoundEffect* privGetSoundEffect(const std::string& key);

	void privMuteAll();
	void privSetUniversalVolume(float vol);

	//custom listener mechanics
	void privSetListenerLocation(Vect pos, Vect dir, Vect up);
	void privSetListenerLocation(Matrix mat);

	//attorney only
	friend class AudioAttorney;
	static ma_engine& getEngine() { return aEngine; } //attorney only 
	static void UpdateDefaultListener();
	static void Delete();
	//static const std::string& getMusicPath() { return Instance().defaultMusicPath; } //will probably be private / attorney only eventually
	//static const std::string& getFXPath() { return Instance().defaultFXPath; } //will probably be private / attorney only eventually
public:
	//loads / gets
	static void LoadMusic(const std::string& key, const std::string& path) { Instance().privLoadMusic(key, path); }
	static void LoadSFX(const std::string& key, const std::string& path) { Instance().privLoadSFX(key, path); }
	static Music* GetMusic(const std::string& key) { return Instance().privGetMusic(key); }
	static SoundEffect* GetSoundEffect(const std::string& key) { return Instance().privGetSoundEffect(key); }

	//volume control
	static void MuteAllSounds() { Instance().privMuteAll(); }
	static void SetUniversalVolume(float vol) { Instance().privSetUniversalVolume(vol); }

	//custom listener functionality
	static void SetListenerLocation(Vect pos, Vect dir, Vect up) { Instance().privSetListenerLocation(pos, dir, up); }
	static void SetListenerLocation(Matrix mat) { Instance().privSetListenerLocation(mat); }
};


#endif _AudioManager
