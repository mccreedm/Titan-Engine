//TRAIterator
//MM 2026

#ifndef _TRAIterator
#define _TRAIterator

class TerrainClass;
class CollisionVolumeAABB;
class TRAIterator
{
public:
	TRAIterator(TerrainClass* _t, int _minI, int _maxI, int _minJ, int _maxJ, int _imgWidth, int _currI, int _currJ);
	TRAIterator(const TRAIterator&) = default;
	TRAIterator& operator=(const TRAIterator&) = default;
	virtual ~TRAIterator() = default;

	const CollisionVolumeAABB& operator*() const;
	TRAIterator& operator++();

	bool operator!=(const TRAIterator& o) const;

private:
	int minI;
	int maxI;
	int minJ;
	int maxJ;
	int imgWidth;

	//current pos
	int currI;
	int currJ;

	TerrainClass* pTerrain;
};

#endif _TRAIterator
