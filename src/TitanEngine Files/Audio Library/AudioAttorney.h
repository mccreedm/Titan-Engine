//AudioAttorney
//MM 2026

#ifndef _AudioAttorney
#define _AudioAttorney

#include "AudioManager.h"

class AudioAttorney
{
public:
	class EngineRetrieval
	{
		friend class Audio;
	private:
		static ma_engine& GetEngine() { return AudioManager::getEngine(); }
	};
	class GameLoop
	{
		friend class Titan;
	private:
		static void UpdateDefaultListener() { AudioManager::UpdateDefaultListener(); }
		static void Delete() { AudioManager::Delete(); }
	};
};

#endif _AudioAttorney
