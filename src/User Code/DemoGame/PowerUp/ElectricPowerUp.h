//ElectricPowerUp
//MM 2026

#ifndef _ElectricPowerUp
#define _ElectricPowerUp

#include "../../../TitanEngine Files/GameObject/GameObject.h"
#include "PowerUpBase.h"

class Tank;
class GraphicsObject_TextureFlat;

class ElectricPowerUp : public PowerUpBase
{
public:
	ElectricPowerUp();
	ElectricPowerUp(const ElectricPowerUp&) = delete; //none for now
	ElectricPowerUp& operator=(const ElectricPowerUp&) = delete;
	~ElectricPowerUp();

	virtual void Draw();
	void Initialize();

	void SceneExit();

	void Collision(Tank*);

private:
};

#endif _ElectricPowerUp