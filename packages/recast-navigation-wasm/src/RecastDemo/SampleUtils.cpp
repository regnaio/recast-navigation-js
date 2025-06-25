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

/*
  `inRange()` source:
  - https://github.com/recastnavigation/recastnavigation/blob/main/RecastDemo/Source/NavMeshTesterTool.cpp#L55
*/
inline bool inRange(const float *v1, const float *v2, const float r, const float h)
{
  const float dx = v2[0] - v1[0];
  const float dy = v2[1] - v1[1];
  const float dz = v2[2] - v1[2];
  return (dx * dx + dz * dz) < r * r && fabsf(dy) < h;
}

/*
  `fixupShortcuts()` source:
  - https://github.com/recastnavigation/recastnavigation/blob/main/RecastDemo/Source/NavMeshTesterTool.cpp#L74
*/
static int rcFixupShortcuts(dtPolyRef *path, int npath, dtNavMeshQuery *navQuery)
{
  if (npath < 3)
    return npath;

  // Get connected polygons
  static const int maxNeis = 16;
  dtPolyRef neis[maxNeis];
  int nneis = 0;

  const dtMeshTile *tile = 0;
  const dtPoly *poly = 0;
  if (dtStatusFailed(navQuery->getAttachedNavMesh()->getTileAndPolyByRef(path[0], &tile, &poly)))
    return npath;

  for (unsigned int k = poly->firstLink; k != DT_NULL_LINK; k = tile->links[k].next)
  {
    const dtLink *link = &tile->links[k];
    if (link->ref != 0)
    {
      if (nneis < maxNeis)
        neis[nneis++] = link->ref;
    }
  }

  // If any of the neighbour polygons is within the next few polygons
  // in the path, short cut to that polygon directly.
  static const int maxLookAhead = 6;
  int cut = 0;
  for (int i = dtMin(maxLookAhead, npath) - 1; i > 1 && cut == 0; i--)
  {
    for (int j = 0; j < nneis; j++)
    {
      if (path[i] == neis[j])
      {
        cut = i;
        break;
      }
    }
  }
  if (cut > 1)
  {
    int offset = cut - 1;
    npath -= offset;
    for (int i = 1; i < npath; i++)
      path[i] = path[i + offset];
  }

  return npath;
}

/*
  `getSteerTarget()` source:
  - https://github.com/recastnavigation/recastnavigation/blob/main/RecastDemo/Source/NavMeshTesterTool.cpp#L123
*/
static bool rcGetSteerTarget(dtNavMeshQuery *navQuery, const float *startPos, const float *endPos,
                             const float minTargetDist,
                             const dtPolyRef *path, const int pathSize,
                             float *steerPos, unsigned char &steerPosFlag, dtPolyRef &steerPosRef,
                             float *outPoints = 0, int *outPointCount = 0)
{
  // Find steer target.
  static const int MAX_STEER_POINTS = 3;
  float steerPath[MAX_STEER_POINTS * 3];
  unsigned char steerPathFlags[MAX_STEER_POINTS];
  dtPolyRef steerPathPolys[MAX_STEER_POINTS];
  int nsteerPath = 0;
  navQuery->findStraightPath(startPos, endPos, path, pathSize,
                             steerPath, steerPathFlags, steerPathPolys, &nsteerPath, MAX_STEER_POINTS);
  if (!nsteerPath)
    return false;

  if (outPoints && outPointCount)
  {
    *outPointCount = nsteerPath;
    for (int i = 0; i < nsteerPath; ++i)
      dtVcopy(&outPoints[i * 3], &steerPath[i * 3]);
  }

  // Find vertex far enough to steer to.
  int ns = 0;
  while (ns < nsteerPath)
  {
    // Stop at Off-Mesh link or when point is further than slop away.
    if ((steerPathFlags[ns] & DT_STRAIGHTPATH_OFFMESH_CONNECTION) ||
        !inRange(&steerPath[ns * 3], startPos, minTargetDist, 1000.0f))
      break;
    ns++;
  }
  // Failed to find good point to steer to.
  if (ns >= nsteerPath)
    return false;

  dtVcopy(steerPos, &steerPath[ns * 3]);
  steerPos[1] = startPos[1];
  steerPosFlag = steerPathFlags[ns];
  steerPosRef = steerPathPolys[ns];

  return true;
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

int SampleUtils::fixupShortcuts(dtPolyRef *path, int npath, dtNavMeshQuery *navQuery)
{
  return rcFixupShortcuts(path, npath, navQuery);
}

RecastGetSteerTargetResult *SampleUtils::getSteerTarget(dtNavMeshQuery *navQuery, const float *startPos, const float *endPos,
                                                        const float minTargetDist,
                                                        const dtPolyRef *path, const int pathSize)
{
  RecastGetSteerTargetResult *result = new RecastGetSteerTargetResult;

  dtStatus status = rcGetSteerTarget(navQuery, startPos, endPos,
                                     minTargetDist, path, pathSize,
                                     result->steerPos, result->steerPosFlag, result->steerPosRef,
                                     result->outPoints, &result->outPointCount);

  return result;
}