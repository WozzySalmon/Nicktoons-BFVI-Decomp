#ifndef GAME_ATERRAINVIS_H
#define GAME_ATERRAINVIS_H

#include "game/AWorldVis.h"
#include "game/ACollisionModelSet.h"
#include "game/ACollisionModelInstance.h"
#include "game/ACollisionObject.h"
#include "toshi/T2GlobalAllocator.h"
#include "toshi/T2SList.h"
#include "toshi/TManagedModel.h"
#include "toshi/TMemory.h"
#include "toshi/TObject.h"
#include "toshi/TTRB.h"

class ATerrainVISGroup;
class ATextureLibrary;
class TKeyframeLibrary;
class TModelSceneObject;

// The terrain of a level (OpenBarnyard's ATerrainInterface has the same). It
// is split into groups; what is seen from each of them is known, and the
// models of the others are loaded and freed while the players walk.

typedef TINT8 ATerrainLODType;
enum {
    ATerrainLODType_None = -1,
    ATerrainLODType_High,
    ATerrainLODType_Low,
    ATerrainLODType_NUMOF
};

// One model of the terrain (0x180 bytes; OpenBarnyard's
// ATerrainSection::ModelNode).
class ATerrainSection : public TObject, public T2SList<ATerrainSection>::Node {
    TDECLARE_CLASS();

public:
    enum {
        FLAG_Glow = 1
    };

    ATerrainSection() TSTRIPPED;
    virtual ~ATerrainSection();

    void Render();
    void SetCreated(TBOOL a_bCreated);

    TBOOL IsFlagSet(TUINT8 a_uiFlag) const TSTRIPPED;
    // Without the null test that a conversion of a pointer has.
    T2GenericSList::Node *GetListNode() TSTRIPPED;

    TManagedModel m_oModel;               // 0x8
    TModelSceneObject *m_pSceneObject;         // 0xC
    AWorldVis m_oWorldVis;                // 0x10
    ACollisionModelSet *m_pCollisionMeshes;     // 0x4C
    ACollisionModelInstance m_oCollisionInstance;    // 0x50
    ACollisionObject m_oCollisionObject;      // 0xA0
    TUINT8 m_uiFlags;                     // 0x170
    TBOOL m_bCreated;                     // 0x174
};

inline ATerrainSection::ATerrainSection()
    : m_pSceneObject(TNULL), m_pCollisionMeshes(TNULL), m_oCollisionObject(this, 0, -1), m_uiFlags(0), m_bCreated(TFALSE)
{
}
inline T2GenericSList::Node *ATerrainSection::GetListNode() { return this; }
inline TBOOL ATerrainSection::IsFlagSet(TUINT8 a_uiFlag) const { return (m_uiFlags & a_uiFlag) ? TTRUE : TFALSE; }

// The memory for the models of one group (0x30 bytes).
class ATerrainLODBlock {
public:
    ATerrainLODBlock(TUINT a_uiHeapSize, const TCHAR *a_szName);
    ~ATerrainLODBlock();

    // Gives the block to a group (TNULL: to none); the group before it is
    // freed.
    void Assign(ATerrainVISGroup *a_pGroup, TINT a_eLODType);
    void Unassign();
    void UpdateLastAccessTime();

    // For the TTRB's memory functions: the block, and where the sizes are
    // added up (or TNULL).
    struct TRBContext {
        TRBContext() : m_puiAllocatedSize(TNULL) {}

        ATerrainLODBlock *m_pBlock;  // 0x0
        TUINT32 *m_puiAllocatedSize; // 0x4
    };

    // The file's data goes into this block.
    void SetupTRB(TTRB *a_pTRB, TRBContext *a_pContext);

    static void *TRBAlloc(TTRB::AllocType a_eType, TUINT32 a_uiSize, TINT16 a_iAlignment, TUINT32 a_uiUnused, void *a_pUserData);
    static void TRBFree(TTRB::AllocType a_eType, void *a_pMem, TINT16 a_iAlignment, TUINT32 a_uiUnused, void *a_pUserData);

    TMemory::MemBlock *GetMemBlock() const { return m_pMemBlock; }

    // Whether its group's models are being loaded.
    TBOOL IsGroupLoading(TINT a_eLODType) const TSTRIPPED;

    TRBContext m_oContext;          // 0x0
    TRBContext m_oTRBContext;             // 0x8
    ATerrainVISGroup *m_pGroup;     // 0x10
    TINT m_eLODType;                // 0x14
    TFLOAT m_fLastAccessTime;       // 0x18
    TUINT m_uiHeapSize;             // 0x1C
    TMemory::MemBlock *m_pMemBlock; // 0x20
    T2MemoryAllocator m_oAllocator;      // 0x24
    TBOOL m_bUnused;                // 0x2C
};

// A group (0x64 bytes; OpenBarnyard's ATerrainSection).
class ATerrainVISGroup {
public:
    // For the high LOD; the low one's are the next bits.
    enum {
        FLAG_Loaded = 1,
        FLAG_Loading = 4,
        FLAG_Queued = 0x10,
        FLAG_Ready = 0x40
    };

    // Whether that point is above its collision.
    TBOOL IsPointInside(const TVector4 &a_rcPoint, TFLOAT a_fMaxDistance);
    // The first group under that point whose high LOD isn't loaded, or TNULL.
    ATerrainVISGroup *FindUnloadedGroupBelow(const TVector4 &a_rcPosition);
    void SetLODReady(TINT a_eLODType, TBOOL a_bReady);
    void LoadModels(TINT a_eLODType);
    void RemoveFromStreamingQueue();
    TBOOL IsMatLibLoaded(TINT a_eLODType);
    // From a file of its own, or (a_pTRB) from one with those of all groups.
    void LoadCollision(TTRB *a_pTRB);
    void LoadMatlib(TINT a_eLODType);
    void Destroy();
    void DestroyLOD(TINT a_eLODType);
    void UnloadMatlib(TINT a_eLODType);

    // Always inlined.
    TBOOL IsFlagSet(TUINT32 a_uiFlags) const TSTRIPPED;
    TBOOL IsLODLoaded(TINT a_eLODType) const TSTRIPPED;
    TBOOL IsLODLoading(TINT a_eLODType) const TSTRIPPED;
    TBOOL IsLODQueued(TINT a_eLODType) const TSTRIPPED;
    TBOOL IsLODReady(TINT a_eLODType) const TSTRIPPED;
    TINT GetLODCount(TINT a_eLODType) const TSTRIPPED;
    void GetLODBlocks(TINT a_eLODType, ATerrainLODBlock **&a_rppBlocks, TINT &a_riNumBlocks) TSTRIPPED;

    const TCHAR *m_szName;                 // 0x0
    const TCHAR **m_aszHighModels;         // 0x4
    const TCHAR **m_aszLowModels;          // 0x8
    TINT m_iNumHighModels;                 // 0xC
    TINT m_iNumLowModels;                  // 0x10
    TUINT8 *m_apuiLODFlags[2];             // 0x14
    const TCHAR *m_szCollision;            // 0x1C
    ATerrainSection *m_pCollision;         // 0x20
    ATerrainSection **m_appModels[ATerrainLODType_NUMOF]; // 0x24
    const TCHAR *m_szHighMatLib;           // 0x2C
    TTRB *m_pHighMatLibTRB;                // 0x30
    ATextureLibrary *m_pHighMatLib;        // 0x34
    const TCHAR *m_szLowMatLib;            // 0x38
    TTRB *m_pLowMatLibTRB;                 // 0x3C
    ATextureLibrary *m_pLowMatLib;         // 0x40
    ATerrainLODType *m_peVisibility;       // 0x44: which LOD of every group is seen from here
    TUINT32 m_uiFlags;                     // 0x48
    TUINT16 m_uiNumHighBlocks;             // 0x4C
    TUINT16 m_uiNumLowBlocks;              // 0x4E
    ATerrainLODBlock **m_ppHighBlocks;     // 0x50
    ATerrainLODBlock **m_ppLowBlocks;      // 0x54
    TUINT8 *m_puiHighModelBlocks;          // 0x58: the block of each model
    TUINT8 *m_puiLowModelBlocks;           // 0x5C
    TUINT8 m_uiCollisionBlock;             // 0x60
    TUINT8 m_uiHighMatLibBlock;            // 0x61
    TUINT8 m_uiLowMatLibBlock;             // 0x62
};

inline TBOOL ATerrainVISGroup::IsFlagSet(TUINT32 a_uiFlags) const { return (m_uiFlags & a_uiFlags) ? TTRUE : TFALSE; }
inline TBOOL ATerrainVISGroup::IsLODLoaded(TINT a_eLODType) const { return IsFlagSet(FLAG_Loaded << a_eLODType); }
inline TBOOL ATerrainVISGroup::IsLODLoading(TINT a_eLODType) const { return IsFlagSet(FLAG_Loaded << (a_eLODType + ATerrainLODType_NUMOF)); }
inline TBOOL ATerrainVISGroup::IsLODQueued(TINT a_eLODType) const { return IsFlagSet(FLAG_Queued << a_eLODType); }
inline TBOOL ATerrainVISGroup::IsLODReady(TINT a_eLODType) const { return IsFlagSet(FLAG_Ready << a_eLODType); }
inline TBOOL ATerrainLODBlock::IsGroupLoading(TINT a_eLODType) const
{
    if (m_pGroup)
        return m_pGroup->IsLODLoading(a_eLODType);
    return TFALSE;
}
inline TINT ATerrainVISGroup::GetLODCount(TINT a_eLODType) const
{
    return a_eLODType == ATerrainLODType_High ? m_iNumHighModels : m_iNumLowModels;
}
inline void ATerrainVISGroup::GetLODBlocks(TINT a_eLODType, ATerrainLODBlock **&a_rppBlocks, TINT &a_riNumBlocks)
{
    if (a_eLODType == ATerrainLODType_High) {
        a_riNumBlocks = m_uiNumHighBlocks;
        a_rppBlocks = m_ppHighBlocks;
    } else {
        a_riNumBlocks = m_uiNumLowBlocks;
        a_rppBlocks = m_ppLowBlocks;
    }
}

// "terrainvis" in a level's file (0x44 bytes).
class ATerrainVIS {
public:
    void Destroy();

    const TCHAR *m_szKeyLib;              // 0x0
    const TCHAR *m_szMatLib;              // 0x4
    const TCHAR *m_szSkeleton;            // 0x8: not used
    TKeyframeLibrary *m_pKeyLib;          // 0xC
    ATextureLibrary *m_pMatLib;           // 0x10
    TTRB *m_pMatLibTRB;                   // 0x14
    void *m_pLocators;                    // 0x18
    TINT m_iNumGroups;                    // 0x1C
    ATerrainVISGroup *m_pGroups;          // 0x20
    TUINT m_uiHighBlockSize;              // 0x24
    TINT m_iNumHighBlocks;                // 0x28
    ATerrainLODBlock **m_ppHighBlocks;    // 0x2C
    TUINT m_uiLowBlockSize;               // 0x30
    TINT m_iNumLowBlocks;                 // 0x34
    ATerrainLODBlock **m_ppLowBlocks;     // 0x38
    TINT m_iPersistantBlockSize;          // 0x3C
    ATerrainLODBlock *m_pPersistantBlock; // 0x40: the data that stays
};

// "orderdvis": in which order the groups are loaded, for each current one.
struct ATerrainOrderDVIS {
    struct Info {
        TUINT16 m_uiGroup;   // 0x0
        TUINT16 m_eLODType;  // 0x2
    };

    TINT m_iCount;  // 0x0
    Info *m_pInfos; // 0x4
};

#endif
