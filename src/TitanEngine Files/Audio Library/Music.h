//Music
//MM 2026

#ifndef _Music
#define _Music

#include "miniaudio.h"
#include "Audio.h"
#include "Vect.h"

class Music : public Audio
{
public:
	Music() = delete;

	Music(const std::string& audioFileName);
	Music(const Music&) = delete; //none for now
	Music& operator=(const Music&) = delete;
	virtual ~Music() = default;
private:
	const std::string defaultMusicPath;
};


#endif _Music
