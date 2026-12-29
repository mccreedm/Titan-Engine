//SoundEffect
//MM 2026

#include "SoundEffect.h"
#include "Audio.h"
#include "AudioManager.h"

SoundEffect::SoundEffect(const std::string& audioFileName)
	:Audio(audioFileName, AUDIO_TYPE::SoundEffect)
{
	LoopingOff();
	EnableSpatialization();
}
