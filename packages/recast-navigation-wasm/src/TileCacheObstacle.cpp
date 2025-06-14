#include "./TileCacheObstacle.h"

dtObstacleCylinder *TileCacheObstacle::cylinder() const
{
  return &m_tileCacheObstacle->cylinder;
}

dtObstacleBox *TileCacheObstacle::box() const
{
  return &m_tileCacheObstacle->box;
}

dtObstacleOrientedBox *TileCacheObstacle::orientedBox() const
{
  return &m_tileCacheObstacle->orientedBox;
}