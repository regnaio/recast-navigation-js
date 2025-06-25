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
  https://github.com/recastnavigation/recastnavigation/blob/main/RecastDemo/Include/NavMeshTesterTool.h#L53
*/
static const int MAX_POLYS = 256;
static const int MAX_SMOOTH = 2048;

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

/*
  https://github.com/recastnavigation/recastnavigation/blob/main/RecastDemo/Source/NavMeshTesterTool.cpp#L663
*/
dtStatus rcComputeSmoothPath(dtNavMesh *navMesh, dtNavMeshQuery *navQuery,
                             dtPolyRef startRef, dtPolyRef endRef,
                             const float *startPos, const float *endPos, /* const float *halfExtents, */
                             const dtQueryFilter *filter,
                             dtPolyRef *path, int *pathCount, int maxPath,
                             float *smoothPath, int *smoothPathCount)
{
  // dtPolyRef startRef;
  // navQuery->findNearestPoly(startPos, halfExtents, filter, &startRef, 0);

  // dtPolyRef endRef;
  // navQuery->findNearestPoly(endPos, halfExtents, filter, &endRef, 0);

  // dtPolyRef *pathArray = new dtPolyRef[maxPath];
  // int pathCount;

  dtStatus status = navQuery->findPath(startRef, endRef, startPos, endPos, filter, path, pathCount, maxPath);

  // int smoothPathCount = 0;
  // float *smoothPath = new float[MAX_SMOOTH * 3];

  if (pathCount)
  {
    // Iterate over the path to find smooth path on the detail mesh surface.
    dtPolyRef polys[MAX_POLYS];
    memcpy(polys, path, sizeof(dtPolyRef) * *pathCount);
    int npolys = *pathCount;

    float iterPos[3], targetPos[3];
    navQuery->closestPointOnPoly(startRef, startPos, iterPos, 0);
    navQuery->closestPointOnPoly(polys[npolys - 1], endPos, targetPos, 0);

    static const float STEP_SIZE = 0.5f;
    static const float SLOP = 0.01f;

    int nSmoothPath = 0;

    dtVcopy(&smoothPath[nSmoothPath * 3], iterPos);
    nSmoothPath++;

    // Move towards target a small advancement at a time until target reached or
    // when ran out of memory to store the path.
    while (npolys && nSmoothPath < MAX_SMOOTH)
    {
      // Find location to steer towards.
      float steerPos[3];
      unsigned char steerPosFlag;
      dtPolyRef steerPosRef;

      if (!rcGetSteerTarget(navQuery, iterPos, targetPos, SLOP,
                            polys, npolys, steerPos, steerPosFlag, steerPosRef))
        break;

      bool endOfPath = (steerPosFlag & DT_STRAIGHTPATH_END) ? true : false;
      bool offMeshConnection = (steerPosFlag & DT_STRAIGHTPATH_OFFMESH_CONNECTION) ? true : false;

      // Find movement delta.
      float delta[3], len;
      dtVsub(delta, steerPos, iterPos);
      len = dtMathSqrtf(dtVdot(delta, delta));
      // If the steer target is end of path or off-mesh link, do not move past the location.
      if ((endOfPath || offMeshConnection) && len < STEP_SIZE)
        len = 1;
      else
        len = STEP_SIZE / len;
      float moveTgt[3];
      dtVmad(moveTgt, iterPos, delta, len);

      // Move
      float result[3];
      dtPolyRef visited[16];
      int nvisited = 0;
      navQuery->moveAlongSurface(polys[0], iterPos, moveTgt, filter,
                                 result, visited, &nvisited, 16);

      npolys = dtMergeCorridorStartMoved(polys, npolys, MAX_POLYS, visited, nvisited);
      npolys = rcFixupShortcuts(polys, npolys, navQuery);

      float h = 0;
      navQuery->getPolyHeight(polys[0], result, &h);
      result[1] = h;
      dtVcopy(iterPos, result);

      // Handle end of path and off-mesh links when close enough.
      if (endOfPath && inRange(iterPos, steerPos, SLOP, 1.0f))
      {
        // Reached end of path.
        dtVcopy(iterPos, targetPos);
        if (nSmoothPath < MAX_SMOOTH)
        {
          dtVcopy(&smoothPath[nSmoothPath * 3], iterPos);
          nSmoothPath++;
        }
        break;
      }
      else if (offMeshConnection && inRange(iterPos, steerPos, SLOP, 1.0f))
      {
        // Reached off-mesh connection.
        float startPos[3], endPos[3];

        // Advance the path up to and over the off-mesh connection.
        dtPolyRef prevRef = 0, polyRef = polys[0];
        int npos = 0;
        while (npos < npolys && polyRef != steerPosRef)
        {
          prevRef = polyRef;
          polyRef = polys[npos];
          npos++;
        }
        for (int i = npos; i < npolys; ++i)
          polys[i - npos] = polys[i];
        npolys -= npos;

        // Handle the connection.
        status = navMesh->getOffMeshConnectionPolyEndPoints(prevRef, polyRef, startPos, endPos);
        if (dtStatusSucceed(status))
        {
          if (nSmoothPath < MAX_SMOOTH)
          {
            dtVcopy(&smoothPath[nSmoothPath * 3], startPos);
            nSmoothPath++;
            // Hack to make the dotted path not visible during off-mesh connection.
            if (nSmoothPath & 1)
            {
              dtVcopy(&smoothPath[nSmoothPath * 3], startPos);
              nSmoothPath++;
            }
          }
          // Move position at the other side of the off-mesh link.
          dtVcopy(iterPos, endPos);
          float eh = 0.0f;
          navQuery->getPolyHeight(polys[0], iterPos, &eh);
          iterPos[1] = eh;
        }
      }

      // Store results.
      if (nSmoothPath < MAX_SMOOTH)
      {
        dtVcopy(&smoothPath[nSmoothPath * 3], iterPos);
        nSmoothPath++;
      }

      *smoothPathCount = nSmoothPath;
    }
  }

  return status;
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

dtStatus SampleUtils::computeSmoothPath(dtNavMesh *navMesh, dtNavMeshQuery *navQuery,
                                        dtPolyRef startRef, dtPolyRef endRef,
                                        const float *startPos, const float *endPos,
                                        const dtQueryFilter *filter,
                                        UnsignedIntArray *path, IntRef *pathCount, int maxPath,
                                        FloatArray *smoothPath, IntRef *smoothPathCount)
{
  dtPolyRef *pathArray = new dtPolyRef[maxPath];

  float *smoothPathArray = new float[MAX_SMOOTH * 3];

  dtStatus status = rcComputeSmoothPath(navMesh, navQuery,
                                        startRef, endRef,
                                        startPos, endPos,
                                        filter,
                                        pathArray, &pathCount->value, maxPath,
                                        smoothPathArray, &smoothPathCount->value);

  path->copy(pathArray, pathCount->value);
  delete[] pathArray;

  smoothPath->copy(smoothPathArray, smoothPathCount->value);
  delete[] smoothPathArray;

  return status;
}
