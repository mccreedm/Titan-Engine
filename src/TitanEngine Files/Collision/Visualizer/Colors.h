//Colors.h
//MM 2026

#ifndef _Colors
#define _Colors

#include "Vect.h"

class Colors
{
public:
	Colors() = default;
	Colors(const Colors&) = delete; //none for now
	Colors& operator=(const Colors&) = delete;
	virtual ~Colors() = default;

	static const Vect Black;
	static const Vect White;
	static const Vect Red;
	static const Vect Green;
	static const Vect Blue;
	static const Vect Yellow;

};

#endif _Colors
