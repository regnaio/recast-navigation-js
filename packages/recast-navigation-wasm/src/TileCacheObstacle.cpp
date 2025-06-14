#include "./TileCacheObstacle.h"

const dtObstacleCylinder *TileCacheObstacle::cylinder() const
{
  return &m_tileCacheObstacle->cylinder;
}

const dtObstacleBox *TileCacheObstacle::box() const
{
  return &m_tileCacheObstacle->box;
}

const dtObstacleOrientedBox *TileCacheObstacle::orientedBox() const
{
  return &m_tileCacheObstacle->orientedBox;
}