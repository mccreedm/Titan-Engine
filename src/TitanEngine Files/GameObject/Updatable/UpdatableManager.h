//UpdatableManager
//MM 2026

#ifndef _UpdatableManager
#define _UpdatableManager

//forward declare our Updatable aspect
class Updatable;
#include <list>

class UpdatableManager
{
private:
	using StorageList = std::list<Updatable*>;
	StorageList updateList;
public:
	UpdatableManager() = default;
	UpdatableManager(const UpdatableManager&) = delete; //none for now
	UpdatableManager& operator=(const UpdatableManager&) = delete;
	~UpdatableManager() = default;

	void Deregister(Updatable* _u); //remove from our storagelist...
	void Register(Updatable* _u); //...and add to it too
	void ProcessElements();

	using StorageListRef = StorageList::iterator;
};


#endif _UpdatableManager