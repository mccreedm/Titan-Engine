//FirePowerUp
//MM 2026

#include "../../../TitanEngine Files/GameObject/GameObject.h"
#include "PowerUpBase.h"

#ifndef _FirePowerUp
#define _FirePowerUp

class Tank;
class GraphicsObject_TextureFlat;

class FirePowerUp : public PowerUpBase
{
public:
	FirePowerUp();
	FirePowerUp(const FirePowerUp&) = delete; //none for now
	FirePowerUp& operator=(const FirePowerUp&) = delete;
	~FirePowerUp();

	virtual void Draw();
	void Initialize();

	void SceneExit();

	void Collision(Tank*);

private:
};

#endif _FirePowerUp