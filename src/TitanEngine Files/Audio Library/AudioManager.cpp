//AudioManager
//MM 2026

#include "AudioManager.h"

#define MINIAUDIO_IMPLEMENTATION
#include "miniaudio.h"
#include <iostream>
#include "../Scene/Scene.h"
#include "../Asset Managers/Camera/CameraManager.h"
#include "../Scene/SceneManager.h"
#include "Music.h"
#include "SoundEffect.h"
#include "Camera.h"

AudioManager* AudioManager::ptrInstance = nullptr; //important for singletons, initialize to nullptr
ma_engine AudioManager::aEngine;

/// <summary>
/// \ingroup Audio AudioManager SoundEffect Music
/// Creates engine and updates it with current listener information in case of spatialization. Throws an error if the engine fails to initialize. <br>
/// Also sets the paths for the FX and Music folders.
/// </summary>
AudioManager::AudioManager()
	:defaultFXPath("../Assets/Audio/FX/"), defaultMusicPath("../Assets/Audio/Music/")
{
	///https://miniaud.io/docs/manual/index.html see 1.2 High Level API section - init starts our engine with the first parameter being the config - NULL = default
	ma_result res = ma_engine_init(NULL, &aEngine);
	if (res != MA_SUCCESS)
	{
		DebugMsg::out("FAILURE TO INIT\n");
		return;
	}
	UpdateDefaultListener();

}

/// <summary>
/// \ingroup Audio AudioManager SoundEffect Music
/// Loads Music under a key specified by the user, taking both that key and the audio path as parameters. Throws an error if Music already loaded.
/// </summary>
/// <param name="key"></param>
/// <param name="path"></param>
void AudioManager::privLoadMusic(const std::string& key, const std::string& path)
{
	std::map<std::string, Music*>::iterator it = musicMap.find(key); //search @ key pos to find model
	//case 1: music already loaded
	if (it != musicMap.end())
	{

		throw std::invalid_argument("Music already loaded: " + key);
		return;
	}
	else
	{
		//case 2: create new music and insert into map
		musicMap[key] = new Music((defaultMusicPath + path).c_str());
	}
}

/// <summary>
/// \ingroup Audio AudioManager SoundEffect Music
/// Loads Sound Effect under a key specified by the user, taking both that key and the audio path as parameters. Throws an error if Sound Effect already loaded.
/// </summary>
/// <param name="key"></param>
/// <param name="path"></param>
void AudioManager::privLoadSFX(const std::string& key, const std::string& path)
{
	std::map<std::string, SoundEffect*>::iterator it = sfxMap.find(key); //search @ key pos to find model
	//case 1: sfx already loaded
	if (it != sfxMap.end())
	{

		throw std::invalid_argument("SoundEffect already loaded: " + key);
		return;
	}
	else
	{
		//case 2: create new sfx and insert into map
		sfxMap[key] = new SoundEffect((defaultFXPath + path).c_str());
	}
}

/// <summary>
/// \ingroup Audio AudioManager SoundEffect Music
/// Retrieves Music from the Music map using a key. Throws an error if Music could not be found in the map under that key.
/// </summary>
/// <param name="key"></param>
/// <returns></returns>
Music* AudioManager::privGetMusic(const std::string& key)
{
	std::map<std::string, Music*>::iterator it = musicMap.find(key); //again, search @ key pos to find model
	//case 1: music not found
	if (it == musicMap.end())
	{
		throw std::invalid_argument("Music not found: " + key);
		return nullptr;
	}
	else
	{
		//case 2: return the second part of the map pair - the music ptr
		return it->second;
	}
}

/// <summary>
/// \ingroup Audio AudioManager SoundEffect Music
/// Retrieves Sound Effect from the Sound Effect map using a key. Throws an error if Sound Effect could not be found in the map under that key.
/// </summary>
/// <param name="key"></param>
/// <returns></returns>
SoundEffect* AudioManager::privGetSoundEffect(const std::string& key)
{
	std::map<std::string, SoundEffect*>::iterator it = sfxMap.find(key); //again, search @ key pos to find model
	//case 1: music not found
	if (it == sfxMap.end())
	{
		throw std::invalid_argument("SFX not found: " + key);
		return nullptr;
	}
	else
	{
		//case 2: return the second part of the map pair - the music ptr
		return it->second;
	}
}

/// <summary>
/// \ingroup Audio AudioManager SoundEffect Music
/// Mutes all of the sounds by reducing the audio engine's volume to zero.
/// </summary>
void AudioManager::privMuteAll()
{
	ma_engine_set_volume(&aEngine, 0.0f);
}

/// <summary>
/// \ingroup Audio AudioManager SoundEffect Music
/// Sets volume of all sounds to a float specified by the user. Higher value of float corresponds with higher audio volume.
/// </summary>
/// <param name="vol"></param>
void AudioManager::privSetUniversalVolume(float vol)
{
	ma_engine_set_volume(&aEngine, vol);
}

/// <summary>
/// \ingroup Audio AudioManager SoundEffect Music
/// /brief Sets the Custom Listener to the location specified by the user. This version takes Vect parameters.
/// 
/// This function sets the Custom Listener to the location specified by the pos, dir, and up Vect parameters.<br>
/// This function can be used in two ways:<br>
/// (1) To set up a custom listener initially.<br>
/// (2) To update a custom listener's location. In doing so, this function is best suited to be called EVERY TIME the intended listener's location is updated.
/// </summary>
/// <param name="pos"></param>
/// <param name="dir"></param>
/// <param name="up"></param>
void AudioManager::privSetListenerLocation(Vect pos, Vect dir, Vect up)
{
	ma_engine_listener_set_position(&aEngine, 0, pos.X(), pos.Y(), pos.Z());
	ma_engine_listener_set_direction(&aEngine, 0, dir.X(), dir.Y(), dir.Z());
	ma_engine_listener_set_world_up(&aEngine, 0, up.X(), up.Y(), up.Z());
}

/// <summary>
/// \ingroup Audio AudioManager SoundEffect Music
/// /brief Sets the Custom Listener to the location specified by the user. This version takes a single Matrix parameter.
/// 
/// This function sets the Custom Listener to the location specified by Matrix parameter. It retrieves the information from the Matrix within the function.<br>
/// This function can be used in two ways:<br>
/// (1) To set up a custom listener initially.<br>
/// (2) To update a custom listener's location. In doing so, this function is best suited to be called EVERY TIME the intended listener's location is updated.<br>
/// </summary>
/// <param name="mat"></param>
void AudioManager::privSetListenerLocation(Matrix mat)
{
	Vect pos = mat.get(ROW_3);
	Vect up(0, 1, 0);
	Vect dir = pos + Vect(0, 0, 1);

	ma_engine_listener_set_position(&aEngine, 0, pos.X(), pos.Y(), pos.Z());
	ma_engine_listener_set_direction(&aEngine, 0, dir.X(), dir.Y(), dir.Z());
	ma_engine_listener_set_world_up(&aEngine, 0, up.X(), up.Y(), up.Z());
}

/// <summary>
/// /brief Updates engine's listener to current camera information.
/// 
/// Updates the engine's listener with the current information of the camera. First, this function retrieves the Camera from the scene.<br> 
/// Then, it gets the position, direction, and up vectors of the camera.<br>
/// Finally, it updates the listener with those specifications.<br>
/// <br>
/// This function is PRIVATE, only being accessed by the Titan file itself. It should NOT be accessed by the user, and given the AudioAttorney, will fail if the user tries.
/// </summary>
void AudioManager::UpdateDefaultListener()
{
	Camera* pCam3D = SceneManager::getCurrScene()->getCamManager()->getCam();

	Vect pos, dir, up;

	//get pos and store it
	pCam3D->getPos(pos);

	//same with dir
	pCam3D->getDir(dir);

	//same with up
	pCam3D->getUp(up);

	ma_engine_listener_set_position(&aEngine, 0, pos.X(), pos.Y(), pos.Z());
	ma_engine_listener_set_direction(&aEngine, 0, dir.X(), dir.Y(), dir.Z());
	ma_engine_listener_set_world_up(&aEngine, 0, up.X(), up.Y(), up.Z());

	//DebugMsg::out("Camera Pos: %f %f %f \n", pos.X(), pos.Y(), pos.Z());
	//DebugMsg::out("Camera Dir: %f %f %f \n", dir.X(), dir.Y(), dir.Z());
	//DebugMsg::out("Camera Up: %f %f %f \n", up.X(), up.Y(), up.Z());
	//DebugMsg::out("\n");
}

/// <summary>
/// /brief Uninitializes the audio engine before uninitializing and deleting all audio from both maps.
/// \ingroup Audio AudioManager SoundEffect Music
/// 
/// This function first uninitializes the audio engine.<br>
/// It then proceeds to iterate through both maps, unitializing all of the audio before deleting them.<br>
/// Finally, as with all other singletons, it deletes the instance of the Audio Manager entirely.<br>
/// <br>
/// This function is PRIVATE, only being accessed by the Titan file itself. It should NOT be accessed by the user, and given the AudioAttorney, will fail if the user tries.
/// </summary>
void AudioManager::Delete()
{

	if (ptrInstance != nullptr)
	{
		for (std::map< std::string, SoundEffect*>::iterator it = ptrInstance->sfxMap.begin(); it != ptrInstance->sfxMap.end(); it++)
		{
			//INCREDIBLY IMPORTANT: UNINIT BEFORE DELETION!!!!!!!!
			it->second->Uninit();
			delete it->second;
		}
		ptrInstance->sfxMap.clear();

		for (std::map< std::string, Music*>::iterator it = ptrInstance->musicMap.begin(); it != ptrInstance->musicMap.end(); it++)
		{
			//INCREDIBLY IMPORTANT: UNINIT BEFORE DELETION!!!!!!!!
			it->second->Uninit();
			delete it->second;
		}
		ptrInstance->musicMap.clear();

		///https://miniaud.io/docs/manual/index.html see 1.2 High Level API section - "The engine must be uninitialized with ma_engine_uninit() when it's no longer needed."
		ma_engine_uninit(&aEngine);

		delete ptrInstance;
		ptrInstance = nullptr;
	}

	//typical ptrinstance deletion as is per usual with singletons
	delete ptrInstance;
	ptrInstance = nullptr;
}