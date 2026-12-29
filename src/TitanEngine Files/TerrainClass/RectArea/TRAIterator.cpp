//TRAIterator
//MM 2026

#include "TRAIterator.h"
#include "../TerrainClass.h"
#include "../../Math/PWMathTools.h"

TRAIterator::TRAIterator(TerrainClass* _t, int _minI, int _maxI, int _minJ, int _maxJ, int _imgWidth, int _currI, int _currJ)
	:pTerrain(_t), minI(_minI), maxI(_maxI), minJ(_minJ), maxJ(_maxJ), imgWidth(_imgWidth), currI(_currI), currJ(_currJ)
{
}

TRAIterator& TRAIterator::operator++()
{
	currI++;
	
	//check if end of row
	if (currI > maxI)
	{
		currI = minI;
		currJ++;
	}
	return *this;
}

bool TRAIterator::operator!=(const TRAIterator& o) const
{
	return (currI != o.currI || currJ != o.currJ);
}

const CollisionVolumeAABB& TRAIterator::operator*() const
{
	int index = PWMathTools::getCellIndex(currI, currJ, imgWidth);
	return pTerrain->getCellAABB(index);
}
