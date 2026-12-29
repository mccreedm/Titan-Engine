//TerrainRectangleArea
//MM 2026

#ifndef _TerrainRectangleArea
#define _TerrainRectangleArea

class TRAIterator;
class TerrainClass;
class TerrainRectangleArea
{
public:
	TerrainRectangleArea(TerrainClass* _t, int _minI, int _maxI, int _minJ, int _maxJ, int _imgWidth);
	TerrainRectangleArea(const TerrainRectangleArea&) = delete;
	TerrainRectangleArea& operator=(const TerrainRectangleArea&) = delete;
	virtual ~TerrainRectangleArea() = default;

	TRAIterator begin() const;
	TRAIterator end() const;
	bool empty() const;

private:
	int minI;
	int maxI;
	int minJ;
	int maxJ;
	int imgWidth;
	TerrainClass* pTerrain;
};

#endif _TerrainRectangleArea
