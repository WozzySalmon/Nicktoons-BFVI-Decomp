#ifndef GAME_AWORLDVIS_H
#define GAME_AWORLDVIS_H

#include "toshi/Defines.h"

class TMatrix44;
struct AWorldMeshData;
struct RenderData;

// The parts of a model that are seen through its portals (OpenBarnyard's
// AWorldVis, 0x3C bytes). Code in game/Unk7F1820B0.cpp.
struct World;

// "Database" in a terrain model's file.
struct WorldDatabase {
    TINT m_iNumWorlds;
    World **m_ppWorlds; // 0x4
};

struct CellMeshSphere {
    TFLOAT m_afSphere[4];        // 0x0
    AWorldMeshData *m_pCellMesh; // 0x10
};

class AWorldVis {
public:
    typedef void (*t_RenderCallback)(CellMeshSphere *a_pMeshSphere, RenderData *a_pRenderData);

    AWorldVis() __asm__("fn_7F18239C");
    ~AWorldVis();

    void Create(World *a_pWorld) __asm__("fn_7F182414");
    void Reset() __asm__("fn_7F1824AC");
    void Build(const TMatrix44 &a_rcModelView, const TMatrix44 &a_rcProjection, TINT a_iCell) __asm__("fn_7F182504");
    void Render(const TMatrix44 &a_rcModelView, const TMatrix44 &a_rcProjection) __asm__("fn_7F182E8C");

    TUINT8 m_aUnk00[0x38];
    t_RenderCallback m_fnRender; // 0x38
};

#endif
