#pragma once

#include "../recastnavigation/Recast/Include/Recast.h"
#include "../recastnavigation/Detour/Include/DetourStatus.h"
#include "../recastnavigation/Detour/Include/DetourNavMeshBuilder.h"
#include "../recastnavigation/DetourCrowd/Include/DetourCrowd.h"
#include "../recastnavigation/DetourCrowd/Include/DetourPathCorridor.h"
#include "../recastnavigation/DetourTileCache/Include/DetourTileCacheBuilder.h"
#include "./Arrays.h"

class Detour
{
public:
    static const unsigned int FAILURE = DT_FAILURE;
    static const unsigned int SUCCESS = DT_SUCCESS;
    static const unsigned int IN_PROGRESS = DT_IN_PROGRESS;
    static const unsigned int STATUS_DETAIL_MASK = DT_STATUS_DETAIL_MASK;
    static const unsigned int WRONG_MAGIC = DT_WRONG_MAGIC;
    static const unsigned int WRONG_VERSION = DT_WRONG_VERSION;
    static const unsigned int OUT_OF_MEMORY = DT_OUT_OF_MEMORY;
    static const unsigned int INVALID_PARAM = DT_INVALID_PARAM;
    static const unsigned int BUFFER_TOO_SMALL = DT_BUFFER_TOO_SMALL;
    static const unsigned int OUT_OF_NODES = DT_OUT_OF_NODES;
    static const unsigned int PARTIAL_RESULT = DT_PARTIAL_RESULT;
    static const unsigned int ALREADY_OCCUPIED = DT_ALREADY_OCCUPIED;

    static const int VERTS_PER_POLYGON = DT_VERTS_PER_POLYGON;
    static const int NAVMESH_MAGIC = DT_NAVMESH_MAGIC;
    static const int NAVMESH_VERSION = DT_NAVMESH_VERSION;
    static const int NAVMESH_STATE_MAGIC = DT_NAVMESH_STATE_MAGIC;
    static const int NAVMESH_STATE_VERSION = DT_NAVMESH_STATE_VERSION;

    static const int TILECACHE_MAGIC = DT_TILECACHE_MAGIC;
    static const int TILECACHE_VERSION = DT_TILECACHE_VERSION;
    static const unsigned char TILECACHE_NULL_AREA = DT_TILECACHE_NULL_AREA;
    static const unsigned char TILECACHE_WALKABLE_AREA = DT_TILECACHE_WALKABLE_AREA;
    static const unsigned short TILECACHE_NULL_IDX = DT_TILECACHE_NULL_IDX;

    static const unsigned int NULL_LINK = DT_NULL_LINK;
    static const unsigned short EXT_LINK = DT_EXT_LINK;
    static const unsigned int OFFMESH_CON_BIDIR = DT_OFFMESH_CON_BIDIR;

    bool statusSucceed(dtStatus status)
    {
        return dtStatusSucceed(status);
    }

    bool statusFailed(dtStatus status)
    {
        return dtStatusFailed(status);
    }

    bool statusInProgress(dtStatus status)
    {
        return dtStatusInProgress(status);
    }

    bool statusDetail(dtStatus status, unsigned int detail)
    {
        return dtStatusDetail(status, detail);
    }

    dtCrowd *allocCrowd()
    {
        return dtAllocCrowd();
    }

    void freeCrowd(dtCrowd *crowd)
    {
        dtFreeCrowd(crowd);
    }
};

struct CreateNavMeshDataResult
{
    bool success;
    UnsignedCharArray *navMeshData;
};

// Frees off mesh connection arrays allocated by DetourNavMeshBuilder::setOffMeshConnections
inline void freeNavMeshCreateParamsOffMeshConnections(dtNavMeshCreateParams *navMeshCreateParams)
{
    delete[] navMeshCreateParams->offMeshConVerts;
    delete[] navMeshCreateParams->offMeshConRad;
    delete[] navMeshCreateParams->offMeshConDir;
    delete[] navMeshCreateParams->offMeshConAreas;
    delete[] navMeshCreateParams->offMeshConFlags;
    delete[] navMeshCreateParams->offMeshConUserID;

    navMeshCreateParams->offMeshConVerts = nullptr;
    navMeshCreateParams->offMeshConRad = nullptr;
    navMeshCreateParams->offMeshConDir = nullptr;
    navMeshCreateParams->offMeshConAreas = nullptr;
    navMeshCreateParams->offMeshConFlags = nullptr;
    navMeshCreateParams->offMeshConUserID = nullptr;
    navMeshCreateParams->offMeshConCount = 0;
}

class DetourNavMeshBuilder
{
public:
    void setPolyMeshCreateParams(dtNavMeshCreateParams *navMeshCreateParams, rcPolyMesh *polyMesh);

    void setPolyMeshDetailCreateParams(dtNavMeshCreateParams *navMeshCreateParams, rcPolyMeshDetail *polyMeshDetail);

    void setOffMeshConnections(dtNavMeshCreateParams *navMeshCreateParams, int offMeshConCount, float *offMeshConVerts, float *offMeshConRad, unsigned char *offMeshConDirs, unsigned char *offMeshConAreas, unsigned short *offMeshConFlags, unsigned int *offMeshConUserId);

    void freeOffMeshConnections(dtNavMeshCreateParams *navMeshCreateParams);

    CreateNavMeshDataResult *createNavMeshData(dtNavMeshCreateParams &params);
};

class DetourTileCacheBuilder
{
public:
    int buildTileCacheLayer(
        dtTileCacheCompressor *comp,
        dtTileCacheLayerHeader *header,
        const UnsignedCharArray *heights,
        const UnsignedCharArray *areas,
        const UnsignedCharArray *cons,
        UnsignedCharArray *tileCacheData);
};

class DetourPathCorridor
{
public:
    int mergeCorridorStartMoved(UnsignedIntArray *path, const int maxPath,
                               UnsignedIntArray *visited);
    int mergeCorridorEndMoved(UnsignedIntArray *path, const int maxPath,
                             UnsignedIntArray *visited);
    int mergeCorridorStartShortcut(UnsignedIntArray *path, const int maxPath,
                                  UnsignedIntArray *visited);
};
