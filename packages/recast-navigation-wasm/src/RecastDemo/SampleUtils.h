#pragma once

#include <float.h>
#include <math.h>

#include "../recastnavigation/Recast/Include/Recast.h"

#include "../recastnavigation/DetourCrowd/Include/DetourCrowd.h"

#include "../recastnavigation/DetourTileCache/Include/DetourTileCache.h"

#include "../recastnavigation/RecastDemo/Include/Sample.h"

struct RecastGetAgentBoundsResult
{
  float bmin[3];
  float bmax[3];
};

class SampleUtils
{
public:
  bool isectSegAABB(const float *sp, const float *sq,
                    const float *amin, const float *amax);

  dtObstacleRef hitTestObstacle(const dtTileCache *tc, const float *sp, const float *sq);

  RecastGetAgentBoundsResult *getAgentBounds(const dtCrowdAgent *ag);

  int hitTestAgents(dtCrowd *crowd, const float *s, const float *p);
};
