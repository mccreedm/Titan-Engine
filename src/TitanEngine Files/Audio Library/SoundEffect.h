//SoundEffect
//MM 2026

#ifndef _SoundEffect
#define _SoundEffect

#include "miniaudio.h"
#include "Audio.h"
#include <Vect.h>

class SoundEffect : public Audio
{
public:
	SoundEffect() = delete;

	SoundEffect(const std::string& audioFileName);
	SoundEffect(const SoundEffect&) = delete; //none for now
	SoundEffect& operator=(const SoundEffect&) = delete;
	virtual ~SoundEffect() = default;
private:
	const std::string defaultFXPath;
};


#endif _SoundEffect
