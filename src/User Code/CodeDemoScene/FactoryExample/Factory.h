//Factory
//MM 2026

#ifndef _Factory
#define _Factory

//we need this of course
class Scene;
class Bullet;

class Factory
{
private:
	static Factory* ptrInstance; //our instance

	Factory(); // this is private
	Factory(const Factory&) = delete; // don't need an copy constructor for this one
	Factory& operator=(const Factory&) = delete; // don't need an assignment either
	virtual ~Factory() = default;

	static Factory& Instance() //our access reference
	{
		if (ptrInstance == nullptr)
			ptrInstance = new Factory();
		return *ptrInstance;
	};

	Bullet* myBullet;

	Bullet* privCreateBullet();
	void privReturnBullet(Bullet* _b);


public:
	static Bullet* createBullet() { return Instance().privCreateBullet(); }
	static void returnBullet(Bullet* _b) { Instance().privReturnBullet(_b); }
	static void Delete();
};


#endif// _Factory