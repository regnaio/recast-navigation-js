#pragma once

#include <float.h>
#include <math.h>
#include <string.h>

#include "../recastnavigation/Recast/Include/Recast.h"

#include "../recastnavigation/Detour/Include/DetourCommon.h"

#include "../recastnavigation/DetourCrowd/Include/DetourCrowd.h"

#include "../recastnavigation/DetourTileCache/Include/DetourTileCache.h"

#include "../recastnavigation/RecastDemo/Include/Sample.h"

#include "../recastnavigation/RecastDemo/Include/NavMeshTesterTool.h"

#include "../Arrays.h"
#include "../Refs.h"

struct RecastGetAgentBoundsResult
{
  float bmin[3];
  float bmax[3];
};

struct RecastGetSteerTargetResult
{
  dtStatus status;
  float steerPos[3];
  unsigned char steerPosFlag;
  dtPolyRef steerPosRef;
  float *outPoints;
  int outPointCount;
};

class SampleUtils
{
public:
  bool isectSegAABB(const float *sp, const float *sq,
                    const float *amin, const float *amax);

  dtObstacleRef hitTestObstacle(const dtTileCache *tc, const float *sp, const float *sq);

  RecastGetAgentBoundsResult *getAgentBounds(const dtCrowdAgent *ag);

  int hitTestAgents(dtCrowd *crowd, const float *s, const float *p);

  int fixupShortcuts(dtPolyRef *path, int npath, dtNavMeshQuery *navQuery);

  RecastGetSteerTargetResult *getSteerTarget(dtNavMeshQuery *navQuery, const float *startPos, const float *endPos,
                                             const float minTargetDist,
                                             const dtPolyRef *path, const int pathSize);

  dtStatus computeSmoothPath(dtNavMesh *navMesh, dtNavMeshQuery *navQuery,
                             dtPolyRef startRef, dtPolyRef endRef,
                             const float *startPos, const float *endPos,
                             const dtQueryFilter *filter,
                             UnsignedIntArray *path, IntRef *pathCount, int maxPath,
                             FloatArray *smoothPath, IntRef *smoothPathCount);
};
