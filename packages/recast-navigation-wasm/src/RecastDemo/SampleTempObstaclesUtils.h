#include "../recastnavigation/RecastDemo/Include/Sample_TempObstacles.h"

#include "../TileCache.h"

#include "Sample_TempObstacles.cpp"

class SampleTempObstaclesUtils
{
public:
  static bool isectSegAABBCopy(const float *sp, const float *sq,
                               const float *amin, const float *amax)
  {
    float tmin, tmax;
    return isectSegAABB(sp, sq, amin, amax, tmin, tmax);
  }

  static dtObstacleRef *hitTestObstacleCopy(const dtTileCache *tc, const float *sp, const float *sq)
  {
    dtObstacleRef ref = hitTestObstacle(tc, sp, sq);
    return &ref;
  }
};
