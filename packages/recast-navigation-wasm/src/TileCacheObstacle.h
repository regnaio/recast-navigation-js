#pragma once

#include "../recastnavigation/Recast/Include/Recast.h"
#include "../recastnavigation/Detour/Include/DetourStatus.h"
#include "../recastnavigation/Detour/Include/DetourNavMesh.h"
#include "../recastnavigation/Detour/Include/DetourCommon.h"
#include "../recastnavigation/Detour/Include/DetourNavMeshBuilder.h"
#include "../recastnavigation/DetourCrowd/Include/DetourCrowd.h"
#include "../recastnavigation/DetourTileCache/Include/DetourTileCache.h"
#include "../recastnavigation/DetourTileCache/Include/DetourTileCacheBuilder.h"
#include "../recastnavigation/RecastDemo/Contrib/fastlz/fastlz.h"
#include "../recastnavigation/RecastDemo/Include/ChunkyTriMesh.h"

#include <list>

#include "./Arrays.h"
#include "./Vec.h"
#include "./NavMesh.h"

class TileCacheObstacle
{
public:
  dtTileCacheObstacle *m_tileCacheObstacle;

  TileCacheObstacle(dtTileCacheObstacle *tileCacheObstacle) : m_tileCacheObstacle(tileCacheObstacle) {}

  const dtObstacleCylinder *cylinder() const;
  const dtObstacleBox *box() const;
  const dtObstacleOrientedBox *orientedBox() const;
};
