#include <float.h>

#include "Sample_TempObstacles.h"

#include "../TileCache.h"

static bool vendorIsectSegAABB2(const float *sp, const float *sq,
                         const float *amin, const float *amax,
                         float &tmin, float &tmax)
{
  static const float EPS = 1e-6f;

  float d[3];
  rcVsub(d, sq, sp);
  tmin = 0;       // set to -FLT_MAX to get first hit on line
  tmax = FLT_MAX; // set to max distance ray can travel (for segment)

  // For all three slabs
  for (int i = 0; i < 3; i++)
  {
    if (fabsf(d[i]) < EPS)
    {
      // Ray is parallel to slab. No hit if origin not within slab
      if (sp[i] < amin[i] || sp[i] > amax[i])
        return false;
    }
    else
    {
      // Compute intersection t value of ray with near and far plane of slab
      const float ood = 1.0f / d[i];
      float t1 = (amin[i] - sp[i]) * ood;
      float t2 = (amax[i] - sp[i]) * ood;
      // Make t1 be intersection with near plane, t2 with far plane
      if (t1 > t2)
        rcSwap(t1, t2);
      // Compute the intersection of slab intersections intervals
      if (t1 > tmin)
        tmin = t1;
      if (t2 < tmax)
        tmax = t2;
      // Exit with no collision as soon as slab intersection becomes empty
      if (tmin > tmax)
        return false;
    }
  }

  return true;
}

dtObstacleRef vendorHitTestObstacle(const dtTileCache *tc, const float *sp, const float *sq)
{
  float tmin = FLT_MAX;
  const dtTileCacheObstacle *obmin = 0;
  for (int i = 0; i < tc->getObstacleCount(); ++i)
  {
    const dtTileCacheObstacle *ob = tc->getObstacle(i);
    if (ob->state == DT_OBSTACLE_EMPTY)
      continue;

    float bmin[3], bmax[3], t0, t1;
    tc->getObstacleBounds(ob, bmin, bmax);

    if (isectSegAABB(sp, sq, bmin, bmax, t0, t1))
    {
      if (t0 < tmin)
      {
        tmin = t0;
        obmin = ob;
      }
    }
  }
  return tc->getObstacleRef(obmin);
}

class SampleTempObstacles
{
  static bool isectSegAABB(const float *sp, const float *sq,
                           const float *amin, const float *amax)
  {
    float tmin, tmax;
    return vendorIsectSegAABB(sp, sq, amin, amax, tmin, tmax);
  }

  static dtObstacleRef *hitTestObstacle(const dtTileCache *tc, const float *sp, const float *sq)
  {
    dtObstacleRef ref = vendorHitTestObstacle(tc, sp, sq);
    return &ref;
  }
};
