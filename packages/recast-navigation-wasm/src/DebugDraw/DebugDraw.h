#pragma once

#include "../../recastnavigation/DebugUtils/Include/DebugDraw.h"
#include "../../recastnavigation/DebugUtils/Include/RecastDebugDraw.h"
#include "../../recastnavigation/DebugUtils/Include/DetourDebugDraw.h"

class DebugDraw : public duDebugDraw
{
public:
    virtual void depthMask(bool state);
    virtual void texture(bool state);
    virtual void begin(duDebugDrawPrimitives prim, float size = 1.0f);
    virtual void vertex(const float *pos, unsigned int color);
    virtual void vertex(const float x, const float y, const float z, unsigned int color);
    virtual void vertex(const float *pos, unsigned int color, const float *uv);
    virtual void vertex(const float x, const float y, const float z, unsigned int color, const float u, const float v);
    virtual void end();

    virtual void handleDepthMask(bool state) = 0;
    virtual void handleTexture(bool state) = 0;
    virtual void handleBegin(duDebugDrawPrimitives prim, float size = 1.0f) = 0;
    virtual void handleVertexWithColor(const float x, const float y, const float z, unsigned int color) = 0;
    virtual void handleVertexWithColorAndUV(const float x, const float y, const float z, unsigned int color, const float u, const float v) = 0;
    virtual void handleEnd() = 0;

    unsigned int duRGBA(int r, int g, int b, int a);
    unsigned int duRGBAf(float fr, float fg, float fb, float fa);
    unsigned int duIntToCol(int i, int a);
    void duIntToCol(int i, float *col);
    inline unsigned int duMultCol(const unsigned int col, const unsigned int d);
    inline unsigned int duDarkenCol(unsigned int col);
    inline unsigned int duLerpCol(unsigned int ca, unsigned int cb, unsigned int u);
    inline unsigned int duTransCol(unsigned int c, unsigned int a);

    void duCalcBoxColors(unsigned int *colors, unsigned int colTop, unsigned int colSide);
    void duDebugDrawCylinderWire(struct duDebugDraw *dd, float minx, float miny, float minz, float maxx, float maxy, float maxz, unsigned int col, const float lineWidth);
    void duDebugDrawBoxWire(struct duDebugDraw *dd, float minx, float miny, float minz, float maxx, float maxy, float maxz, unsigned int col, const float lineWidth);
    void duDebugDrawArc(struct duDebugDraw *dd, const float x0, const float y0, const float z0, const float x1, const float y1, const float z1, const float h, const float as0, const float as1, unsigned int col, const float lineWidth);
    void duDebugDrawArrow(struct duDebugDraw *dd, const float x0, const float y0, const float z0, const float x1, const float y1, const float z1, const float as0, const float as1, unsigned int col, const float lineWidth);
    void duDebugDrawCircle(struct duDebugDraw *dd, const float x, const float y, const float z, const float r, unsigned int col, const float lineWidth);
    void duDebugDrawCross(struct duDebugDraw *dd, const float x, const float y, const float z, const float size, unsigned int col, const float lineWidth);
    void duDebugDrawBox(struct duDebugDraw *dd, float minx, float miny, float minz, float maxx, float maxy, float maxz, const unsigned int *fcol);
    void duDebugDrawCylinder(struct duDebugDraw *dd, float minx, float miny, float minz, float maxx, float maxy, float maxz, unsigned int col);
    void duDebugDrawGridXZ(struct duDebugDraw *dd, const float ox, const float oy, const float oz, const int w, const int h, const float size, const unsigned int col, const float lineWidth);
    void duAppendCylinderWire(struct duDebugDraw *dd, float minx, float miny, float minz, float maxx, float maxy, float maxz, unsigned int col);
    void duAppendBoxWire(struct duDebugDraw *dd, float minx, float miny, float minz, float maxx, float maxy, float maxz, unsigned int col);
    void duAppendBoxPoints(struct duDebugDraw *dd, float minx, float miny, float minz, float maxx, float maxy, float maxz, unsigned int col);
    void duAppendArc(struct duDebugDraw *dd, const float x0, const float y0, const float z0, const float x1, const float y1, const float z1, const float h, const float as0, const float as1, unsigned int col);
    void duAppendArrow(struct duDebugDraw *dd, const float x0, const float y0, const float z0, const float x1, const float y1, const float z1, const float as0, const float as1, unsigned int col);
    void duAppendCircle(struct duDebugDraw *dd, const float x, const float y, const float z, const float r, unsigned int col);
    void duAppendCross(struct duDebugDraw *dd, const float x, const float y, const float z, const float size, unsigned int col);
    void duAppendBox(struct duDebugDraw *dd, float minx, float miny, float minz, float maxx, float maxy, float maxz, const unsigned int *fcol);
    void duAppendCylinder(struct duDebugDraw *dd, float minx, float miny, float minz, float maxx, float maxy, float maxz, unsigned int col);
};
