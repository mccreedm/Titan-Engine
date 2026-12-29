//TerrainRectangleArea
//MM 2026

#include "TerrainRectangleArea.h"
#include "TRAIterator.h"

TerrainRectangleArea::TerrainRectangleArea(TerrainClass* _t, int _minI, int _maxI, int _minJ, int _maxJ, int _imgWidth)
	:pTerrain(_t), minI(_minI), maxI(_maxI), minJ(_minJ), maxJ(_maxJ), imgWidth(_imgWidth)
{
	minI = std::max(0, _minI);
	minJ = std::max(0, _minJ);
	maxI = std::min(_maxI, imgWidth - 2);
	maxJ = std::min(_maxJ, imgWidth - 2);
}

TRAIterator TerrainRectangleArea::begin() const
{
	return TRAIterator(pTerrain, minI, maxI, minJ, maxJ, imgWidth, minI, minJ);
}

TRAIterator TerrainRectangleArea::end() const
{
	return TRAIterator(pTerrain, minI, maxI, minJ, maxJ, imgWidth, minI, maxJ + 1);
}

bool TerrainRectangleArea::empty() const
{
	//return if invalid / empty
	return (minI > maxI || minJ > maxJ);
}