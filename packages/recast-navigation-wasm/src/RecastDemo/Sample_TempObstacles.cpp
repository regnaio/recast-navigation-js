// #include "./Sample_TempObstacles.h"

// #include "./SampleUtils.cpp"

// /*
//   `hitTestObstacle()` sources:
//   - https://github.com/recastnavigation/recastnavigation/blob/main/RecastDemo/Source/Sample_TempObstacles.cpp#L635
// */
// dtObstacleRef rcHitTestObstacle(const dtTileCache *tc, const float *sp, const float *sq)
// {
//   float tmin = FLT_MAX;
//   const dtTileCacheObstacle *obmin = 0;
//   for (int i = 0; i < tc->getObstacleCount(); ++i)
//   {
//     const dtTileCacheObstacle *ob = tc->getObstacle(i);
//     if (ob->state == DT_OBSTACLE_EMPTY)
//       continue;

//     float bmin[3], bmax[3], t0, t1;
//     tc->getObstacleBounds(ob, bmin, bmax);

//     if (rcIsectSegAABB(sp, sq, bmin, bmax, t0, t1))
//     {
//       if (t0 < tmin)
//       {
//         tmin = t0;
//         obmin = ob;
//       }
//     }
//   }
//   return tc->getObstacleRef(obmin);
// }

// dtObstacleRef Sample_TempObstacles::hitTestObstacle(const dtTileCache *tc, const float *sp, const float *sq)
// {
//   dtObstacleRef ref = rcHitTestObstacle(tc, sp, sq);
//   return ref;
// }
