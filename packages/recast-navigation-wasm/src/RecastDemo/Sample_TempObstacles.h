#include "./Sample.h"

#include "./Sample_TempObstacles.cpp"

class Sample_TempObstacles : public Sample
{
public:
  static dtObstacleRef hitTestObstacle(const dtTileCache *tc, const float *sp, const float *sq)
  {
    dtObstacleRef ref = rcHitTestObstacle(tc, sp, sq);
    return ref;
  }
};
