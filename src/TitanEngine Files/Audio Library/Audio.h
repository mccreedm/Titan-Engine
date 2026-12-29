//Audio
//MM 2026

#ifndef _Audio
#define _Audio

#include "miniaudio.h"
#include <Vect.h>

class Audio
{
public:
	Audio() = delete; //we are going to make the constructor have a string

	Audio(const Audio&) = delete; //none for now
	Audio& operator=(const Audio&) = delete;
	virtual ~Audio() = default;

	virtual void Play();
	virtual void Stop();

	void ChangePitch(float _pitch);
	void ChangeVolume(float _volume);

	//looping
	bool checkIsLooping() { return isLooping; }
	void startFadeOut(float time);
	void setFadeInTime(float time);
	void LoopingOn();
	void LoopingOff();

	//spatialization
	void EnableSpatialization();
	void DisableSpatialization();

	//spatialization effects
	void SetSoundPosition(const Vect& _pos);
	void SetSoundDirection(const Vect& _dir);
	void SetSoundVelocity(const Vect& _vel);
	void SetSoundDoppler(float dFactor);

	enum AUDIO_TYPE
	{
		Music,
		SoundEffect
	};

protected:
	Audio(const std::string& audioFileName, AUDIO_TYPE aType);
	std::string audioPath;
	ma_sound pSound;
	float pitch = 1.0f;
	float volume = 1.0f;

	//looping
	bool isLooping = false;
	float fadeInTime = 0.0f;

private:
	friend class AudioManager;

	void Uninit();
};


#endif _Audio
