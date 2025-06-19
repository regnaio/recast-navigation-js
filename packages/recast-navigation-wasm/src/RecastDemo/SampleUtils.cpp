#include "./SampleUtils.h"

/*
  `isectSegAABB()` sources:
  - https://github.com/recastnavigation/recastnavigation/blob/main/RecastDemo/Source/InputGeom.cpp#L388
  - https://github.com/recastnavigation/recastnavigation/blob/main/RecastDemo/Source/InputGeom.cpp#L388
  - https://github.com/recastnavigation/recastnavigation/blob/main/RecastDemo/Source/CrowdTool.cpp#L45
*/
static bool rcIsectSegAABB(const float *sp, const float *sq,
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

/*
  `hitTestObstacle()` source:
  - https://github.com/recastnavigation/recastnavigation/blob/main/RecastDemo/Source/Sample_TempObstacles.cpp#L635
*/
dtObstacleRef rcHitTestObstacle(const dtTileCache *tc, const float *sp, const float *sq)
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

    if (rcIsectSegAABB(sp, sq, bmin, bmax, t0, t1))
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

/*
  `getAgentBounds()` source:
  - https://github.com/recastnavigation/recastnavigation/blob/main/RecastDemo/Source/CrowdTool.cpp#L84
*/
static void rcGetAgentBounds(const dtCrowdAgent *ag, float *bmin, float *bmax)
{
  const float *p = ag->npos;
  const float r = ag->params.radius;
  const float h = ag->params.height;
  bmin[0] = p[0] - r;
  bmin[1] = p[1];
  bmin[2] = p[2] - r;
  bmax[0] = p[0] + r;
  bmax[1] = p[1] + h;
  bmax[2] = p[2] + r;
}

/*
  `hitTestAgents()` source:
  - https://github.com/recastnavigation/recastnavigation/blob/main/RecastDemo/Source/CrowdTool.cpp#L760
*/
int rcHitTestAgents(dtCrowd *crowd, const float *s, const float *p)
{
  int isel = -1;
  float tsel = FLT_MAX;

  for (int i = 0; i < crowd->getAgentCount(); ++i)
  {
    const dtCrowdAgent *ag = crowd->getAgent(i);
    if (!ag->active)
      continue;
    float bmin[3], bmax[3];
    rcGetAgentBounds(ag, bmin, bmax);
    float tmin, tmax;
    if (rcIsectSegAABB(s, p, bmin, bmax, tmin, tmax))
    {
      if (tmin > 0 && tmin < tsel)
      {
        isel = i;
        tsel = tmin;
      }
    }
  }

  return isel;
}

bool SampleUtils::isectSegAABB(const float *sp, const float *sq,
                               const float *amin, const float *amax)
{
  float tmin, tmax; // TODO: Return these values if needed
  return rcIsectSegAABB(sp, sq, amin, amax, tmin, tmax);
}

dtObstacleRef SampleUtils::hitTestObstacle(const dtTileCache *tc, const float *sp, const float *sq)
{
  dtObstacleRef ref = rcHitTestObstacle(tc, sp, sq);
  return ref;
}

RecastGetAgentBoundsResult *SampleUtils::getAgentBounds(const dtCrowdAgent *ag)
{
  RecastGetAgentBoundsResult *result = new RecastGetAgentBoundsResult;

  rcGetAgentBounds(ag, result->bmin, result->bmax);

  return result;
}

int SampleUtils::hitTestAgents(dtCrowd *crowd, const float *s, const float *p)
{
  return rcHitTestAgents(crowd, s, p);
}
