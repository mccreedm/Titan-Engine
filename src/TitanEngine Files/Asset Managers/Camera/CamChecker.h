//CamChecker
//MM 2026

#ifndef _CamChecker
#define _CamChecker

#include <Vect.h>
#include "../../GameObject/Inputable/Inputable.h"
#include "../../GameObject/Updatable/Updatable.h"

class CamChecker : public Inputable
{
public:
	CamChecker();
	CamChecker(const CamChecker&) = delete; // don't need an copy constructor for this one
	CamChecker& operator=(const CamChecker&) = delete; // don't need an assignment either
	~CamChecker();

	virtual void KeyPressed(AZUL_KEY _k);

private:
};


#endif _CamChecker