//DrawableManager
//MM 2026

#ifndef _DrawableManager
#define _DrawableManager

//forward declare our Updatable aspect
class Drawable;
#include <list>
#include "Camera.h"

class DrawableManager
{
private:
	using StorageList = std::list<Drawable*>;
	StorageList drawList;
public:
	DrawableManager() = default;
	DrawableManager(const DrawableManager&) = delete; //none for now
	DrawableManager& operator=(const DrawableManager&) = delete;
	~DrawableManager() = default;

	void Deregister(Drawable* _u); //remove from our storagelist...
	void Register(Drawable* _u); //...and add to it too
	void ProcessElements();
	void Process2DElements();

	using StorageListRef = StorageList::iterator;

};


#endif _DrawableManager