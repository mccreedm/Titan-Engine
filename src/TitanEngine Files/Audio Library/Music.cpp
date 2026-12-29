//Music
//MM 2026

#include "Music.h"
#include "Audio.h"
#include "AudioManager.h"

Music::Music(const std::string& audioFileName)
	:Audio(audioFileName, AUDIO_TYPE::Music)
{
	isLooping = true;
	LoopingOn();
	DisableSpatialization();
}

