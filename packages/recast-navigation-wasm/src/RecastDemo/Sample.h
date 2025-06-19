#pragma once

#include <float.h>
#include <math.h>

#include "../recastnavigation/Recast/Include/Recast.h"

#include "../recastnavigation/RecastDemo/Include/Sample.h"

class Sample
{
public:
  static bool isectSegAABB(const float *sp, const float *sq,
                           const float *amin, const float *amax);
};
