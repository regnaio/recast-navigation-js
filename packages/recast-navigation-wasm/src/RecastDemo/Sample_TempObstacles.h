#include "../recastnavigation/DetourTileCache/Include/DetourTileCache.h"

#include "./Sample.h"

class Sample_TempObstacles : public Sample
{
public:
  static dtObstacleRef hitTestObstacle(const dtTileCache *tc, const float *sp, const float *sq)
  {
    dtObstacleRef ref = rcHitTestObstacle(tc, sp, sq);
    return ref;
  }
};
