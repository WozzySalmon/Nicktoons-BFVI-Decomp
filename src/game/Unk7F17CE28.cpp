// Stub written by tools/gen_class_stubs.py: only the registration of
// class TRenderInterface: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"
#include "toshi/TTransformObject.h"
#include "toshi/TResource.h"
#include "toshi/T2DynamicVector.h"
#include "toshi/TString8.h"
#include "toshi/TPlane.h"
#include "toshi/TUtil.h"

class TTRB;
class TFile;
class TSkeleton;
class TModelInstance;
struct TTMD;

class T2GlobalAllocator : public T2Allocator {
public:
    virtual void *Malloc(TUINT a_uiSize);
    virtual void *Malloc(TUINT a_uiSize, TUINT a_uiAlignment);
    virtual void Free(void *a_pMem);
    virtual TBOOL CanAllocate(TUINT a_uiSize) const;
    virtual void *TryMalloc(TUINT a_uiSize);
    virtual void *TryMalloc(TUINT a_uiSize, TUINT a_uiAlignment);
    virtual TUINT GetUsedSize() const;
    virtual TUINT GetCapacity() const;
};

extern T2GlobalAllocator lbl_80136388;

class TRenderInterface : public TObject {
    TDECLARE_CLASS();

public:
    void DumpStats();
    TBOOL IsCreated();
    TBOOL IsDisplayCreated();
    void ConnectDefaultViewportHandlers(void *a_pViewport);
    void RenderIndexPrimitive(TINT a_ePrimitiveType, TINT a_iNumVertices, TINT a_iNumPrimitives,
                              TINT a_pIndices, TINT a_pVertices, TINT a_iVertexStride);
    void OnInitializationFailureDevice();
    void OnInitializationFailureDisplay();
    TBOOL CreateSystemResources();

    TBOOL EndScene();
    void DeleteResource(TResource *a_pResource);
    void Unk7F17F188();

    void DestroyResourceRecurse(TResource *a_pResource) __asm__("fn_7F17EE34");
    void DeleteResourceRecurse(TResource *a_pResource) __asm__("fn_7F17EFFC");
    void DeleteResourceAtomic(TResource *a_pResource) __asm__("fn_7F17F04C");
    void FlushDyingResources() __asm__("fn_7F17EEDC");
    void DestroyDyingResources(TResource *a_pResource) __asm__("fn_7F17EF34");

    TUINT8 m_aUnk04[0xC];         // 0x004
    TBOOL m_bCreated;             // 0x010
    TBOOL m_bDisplayCreated;      // 0x014
    TUINT8 m_aUnk18[0x120];       // 0x018
    TNodeTree<TResource> m_Resources; // 0x138
    TUINT32 m_uiResourceCount;    // 0x150
    TUINT32 m_uiFrameCount;       // 0x154
    TBOOL m_bHasDyingResources;   // 0x158
    TUINT8 m_aUnk15C[0x24];       // 0x15C
    TMatrixStack m_oMatrixStack;  // 0x180
};

class TSkeleton {
public:
    void *CreateInstance(TBOOL a_bFlag) __asm__("fn_7F179CB4");
};

class TTRB {
public:
    TTRB() __asm__("__4TTRB");
    ~TTRB();
    TINT Load(TFile *a_pFile, TINT a_iFlags) __asm__("Load__4TTRBPCcUl");

    TUINT32 m_aUnk[0x50];
};

class TModelCollisionData {
public:
    struct S1 {
        S1() {}
        ~S1() {}

        TUINT16 uiUnk1;
        TUINT16 uiUnk2;
    };

    class S1Vector : public T2GenericDynamicVector {
    public:
        S1Vector() : T2GenericDynamicVector(&lbl_80136388, 0x40, 0x40, sizeof(S1)) {}
        ~S1Vector()
        {
            Clear();
            if (m_pAllocator != TNULL)
                Reallocate(0, sizeof(S1));
            else
                m_poElements = TNULL;
        }

        void Clear() __asm__("fn_7F0050B8");
        struct Iterator {
            Iterator(TINT a_iIndex, S1Vector *a_pVector) : m_iIndex(a_iIndex), m_pVector(a_pVector) {}
            Iterator(const Iterator &a_rOther) : m_iIndex(a_rOther.m_iIndex), m_pVector(a_rOther.m_pVector) {}
            TINT m_iIndex;
            S1Vector *m_pVector;
        };

        Iterator Erase(Iterator a_itFrom, Iterator a_itTo) __asm__("fn_7F17DA88");
        void SetSize(TINT a_iNewSize) __asm__("fn_7F17DB24");
        S1 &operator[](TINT a_iIndex) { return *(S1 *)(a_iIndex * sizeof(S1) + (TUINT)m_poElements); }
    };

    struct CollGroup {
        CollGroup() : strName(TNULL), uiUnk1(0), uiNumFaces(0), uiUnk3(0) {}

        TString8 strName;     // 0x0
        TUINT32 uiUnk1;       // 0xC
        TUINT32 uiNumFaces;   // 0x10
        S1Vector vecS1;       // 0x14
        TUINT32 uiUnk3;       // 0x28
    };

    class CollGroupVector : public T2GenericDynamicVector {
    public:
        CollGroupVector() : T2GenericDynamicVector(&lbl_80136388, 0x40, 0x40, sizeof(CollGroup)) {}
        ~CollGroupVector()
        {
            Clear();
            if (m_pAllocator != TNULL)
                Reallocate(0, sizeof(CollGroup));
            else
                m_poElements = TNULL;
        }

        void Clear() __asm__("fn_7F17D824");
        TINT Size() const __asm__("fn_7F0050D8");
        struct Iterator {
            Iterator(TINT a_iIndex, CollGroupVector *a_pVector) : m_iIndex(a_iIndex), m_pVector(a_pVector) {}
            Iterator(const Iterator &a_rOther) : m_iIndex(a_rOther.m_iIndex), m_pVector(a_rOther.m_pVector) {}
            TINT m_iIndex;
            CollGroupVector *m_pVector;
        };

        Iterator Erase(Iterator a_itFrom, Iterator a_itTo);
        void SetSize(TINT a_iNewSize);
        CollGroup &operator[](TINT a_iIndex)
        {
            return *(CollGroup *)(a_iIndex * sizeof(CollGroup) + (TUINT)m_poElements);
        }
    };

    TINT m_iBoneID;              // 0x0
    TUINT8 *m_pVertices;         // 0x4
    TUINT32 m_uiNumVertices;     // 0x8
    TUINT16 *m_pIndices;         // 0xC
    TUINT32 m_uiNumIndices;      // 0x10
    CollGroupVector m_vecCollGroups; // 0x14
    TBOOL m_bUnk28;              // 0x28

    TINT Unk7F17CF58(TINT a_iFace) __asm__("fn_7F17CF58");
};

class TModel {
public:
    virtual TBOOL Create(TTMD *a_pTMD, TBOOL a_bLoad) = 0;
    virtual TBOOL Create(const TCHAR *a_szFileName, TBOOL a_bLoad) = 0;
    virtual void Delete() = 0;
    virtual TBOOL LoadFromFile(const TCHAR *a_szFileName) = 0;
    virtual void Unload() = 0;
    virtual ~TModel();
    virtual TBOOL GetUnknownFlag() = 0;

    TBOOL Unk7F17D0B4();
    TBOOL Unk7F17D0BC();
    TBOOL LoadTRB(TTRB *a_pTRB, TBOOL a_bIsAssetFile);
    TBOOL LoadTRB() __asm__("fn_7F17D17C");
    TBOOL LoadTRB(TFile *a_pFile) __asm__("fn_7F17D0C4");
    TModelInstance *CreateInstance() __asm__("fn_7F17D58C");

    TUINT8 m_aUnk00[4];        // 0x00
    TINT m_iNumInstances;      // 0x04
    TUINT8 m_aUnk08[8];        // 0x08
    TSkeleton *m_pSkeleton;    // 0x10
    TUINT8 m_aUnk14[0xC4];     // 0x14
    TTRB *m_pTRB;              // 0xD8
    TBOOL m_bIsAssetFile;      // 0xDC
};

class TModelInstance {
public:
    TModelInstance(TModel *a_pModel);
    ~TModelInstance();

    TModel *m_pModel;                 // 0x00
    void *m_pSkeletonInstance;        // 0x04
    void *m_fnPreRenderCb;            // 0x08
    void *m_fnCustomRenderCb;         // 0x0C
    void *m_pCustomRenderCbUserData;  // 0x10
    TINT m_iCurrentLOD;               // 0x14
    TINT m_iUnk18;                    // 0x18
};

class TRenderContext {
public:
    enum {
        FLAG_DIRTY = 1 << 0,
        FLAG_FOG = 1 << 1,
        FLAG_HAS_MODELWORLDMATRIX = 1 << 2,
        FLAG_HAS_VIEWWORLDMATRIX = 1 << 3,
        FLAG_UNK4 = 1 << 4,
        FLAG_UNK5 = 1 << 5,
        FLAG_HAS_WORLDPLANES = 1 << 6,
        FLAG_HAS_GUARDWORLDPLANES = 1 << 7,
        FLAG_DIRTY_WORLDMODELMATRIX = 1 << 8,
        FLAG_DIRTY_VIEWMODELMATRIX = 1 << 9,
    };

    enum { NUM_PLANES = 6 };

    virtual ~TRenderContext();
    virtual void SetModelViewMatrix(const TMatrix44 &a_rMatrix) __asm__("fn_7F17DF54");
    virtual void SetWorldViewMatrix(const TMatrix44 &a_rMatrix) __asm__("fn_7F17DFDC");
    virtual void Update() = 0;

    const TMatrix44 &GetViewWorldMatrix() __asm__("fn_7F17E064");
    const TPlane *GetUnkPlanes() __asm__("fn_7F17E254");
    void SetCameraMode(TINT a_eMode);
    void SetDirty(TBOOL a_bDirty);

    TRenderInterface *m_pRenderer; // 0x000
    TUINT32 m_eFlags;              // 0x004
    TUINT32 m_uiClipFlags;         // 0x008
    TINT m_iUnkClip;               // 0x00C
    TINT m_eCameraMode;            // 0x010
    TUINT8 m_aUnk14[0x3C];         // 0x014
    TMatrix44 m_oModelViewMatrix;  // 0x050
    TMatrix44 m_oWorldViewMatrix;  // 0x090
    TUINT8 m_aUnkD0[0x40];         // 0x0D0
    TMatrix44 m_oViewWorldMatrix;  // 0x110
    TUINT8 m_aUnk150[0x120];       // 0x150
    TPlane m_aGuardPlanes[NUM_PLANES];      // 0x270
    TPlane m_aGuardWorldPlanes[NUM_PLANES]; // 0x2D0
    TUINT8 m_aUnk330[0x98];        // 0x330
};

TDEFINE_CLASS_NORUNTIME(TRenderInterface, TObject, 0x10000, 1);

TBOOL TRenderInterface::IsCreated()
{
    return m_bCreated;
}

TBOOL TRenderInterface::IsDisplayCreated()
{
    return m_bDisplayCreated;
}

void TRenderInterface::DumpStats()
{
}

void TRenderInterface::RenderIndexPrimitive(TINT a_ePrimitiveType, TINT a_iNumVertices, TINT a_iNumPrimitives,
                                            TINT a_pIndices, TINT a_pVertices, TINT a_iVertexStride)
{
}

void TRenderInterface::ConnectDefaultViewportHandlers(void *a_pViewport)
{
}

void TRenderInterface::OnInitializationFailureDevice()
{
}

void TRenderInterface::OnInitializationFailureDisplay()
{
}

TBOOL TRenderInterface::CreateSystemResources()
{
    return TTRUE;
}

TBOOL TModel::Unk7F17D0B4()
{
    return TFALSE;
}

TBOOL TModel::Unk7F17D0BC()
{
    return TFALSE;
}

TBOOL TRenderInterface::EndScene()
{
    m_oMatrixStack.IsEmpty();
    return TTRUE;
}

void TRenderInterface::DeleteResource(TResource *a_pResource)
{
    DeleteResourceRecurse(a_pResource->Child());
    DeleteResourceAtomic(a_pResource);
}

void TRenderInterface::Unk7F17F188()
{
    DestroyResourceRecurse(m_Resources.ChildOfRoot());
    FlushDyingResources();
}

TModel::~TModel()
{
}

TBOOL TModel::LoadTRB(TTRB *a_pTRB, TBOOL a_bIsAssetFile)
{
    m_pTRB = a_pTRB;
    m_bIsAssetFile = a_bIsAssetFile;
    return LoadTRB();
}

TModelInstance::TModelInstance(TModel *a_pModel)
{
    m_pModel = a_pModel;
    m_pSkeletonInstance = TNULL;
    m_fnPreRenderCb = TNULL;
    m_fnCustomRenderCb = TNULL;
    m_pCustomRenderCbUserData = TNULL;
    m_iCurrentLOD = 0;
    m_iUnk18 = 0;
}

TModelInstance::~TModelInstance()
{
}

TRenderContext::~TRenderContext()
{
}

void TRenderContext::SetCameraMode(TINT a_eMode)
{
    m_eCameraMode = a_eMode;
    SetDirty(TTRUE);
}

void TRenderContext::SetDirty(TBOOL a_bDirty)
{
    if (a_bDirty) {
        m_eFlags |= FLAG_DIRTY;
        m_eFlags &= ~(FLAG_UNK4 | FLAG_UNK5 | FLAG_HAS_WORLDPLANES | FLAG_HAS_GUARDWORLDPLANES);
    } else {
        m_eFlags &= ~FLAG_DIRTY;
    }
}

void TRenderContext::SetModelViewMatrix(const TMatrix44 &a_rMatrix)
{
    m_eFlags |= FLAG_DIRTY_WORLDMODELMATRIX | FLAG_DIRTY_VIEWMODELMATRIX;
    m_oModelViewMatrix = a_rMatrix;
    m_eFlags &= ~(FLAG_HAS_MODELWORLDMATRIX | FLAG_UNK4);
}

void TRenderContext::SetWorldViewMatrix(const TMatrix44 &a_rMatrix)
{
    m_eFlags |= FLAG_DIRTY_WORLDMODELMATRIX;
    m_oWorldViewMatrix = a_rMatrix;
    m_eFlags &= ~(FLAG_HAS_MODELWORLDMATRIX | FLAG_HAS_VIEWWORLDMATRIX | FLAG_UNK5 | FLAG_HAS_WORLDPLANES |
                  FLAG_HAS_GUARDWORLDPLANES);
}

const TMatrix44 &TRenderContext::GetViewWorldMatrix()
{
    if (!(m_eFlags & FLAG_HAS_VIEWWORLDMATRIX)) {
        m_oViewWorldMatrix.InvertOrthogonal(m_oWorldViewMatrix);
        m_eFlags |= FLAG_HAS_VIEWWORLDMATRIX;
    }
    return m_oViewWorldMatrix;
}

const TPlane *TRenderContext::GetUnkPlanes()
{
    if (!(m_eFlags & FLAG_HAS_GUARDWORLDPLANES)) {
        const TMatrix44 &rViewWorld = GetViewWorldMatrix();
        const TPlane *pIn = m_aGuardPlanes;
        TPlane *pOut = m_aGuardWorldPlanes;
        do {
            TMatrix44::TransformPlaneOrthogonal(*pOut, rViewWorld, *pIn);
            pIn++;
            pOut++;
        } while ((TINT)pIn <= (TINT)&m_aGuardPlanes[NUM_PLANES - 1]);
        m_eFlags |= FLAG_HAS_GUARDWORLDPLANES;
    }
    return m_aGuardWorldPlanes;
}

void TRenderInterface::DestroyDyingResources(TResource *a_pResources)
{
    TResource *pFirst = a_pResources;
    TResource *pResource = a_pResources;
    while (pResource) {
        TResource *pNext = pResource->Next();
        if (pNext == pFirst)
            pNext = TNULL;
        if (pResource->m_eState & TResource::STATE_DYING) {
            if (pResource == pFirst)
                pFirst = pNext;
            DeleteResource(pResource);
        } else {
            TResource *pChild = pResource->Child();
            if (pChild)
                DestroyDyingResources(pChild);
        }
        pResource = pNext;
    }
}

TBOOL TModel::LoadTRB(TFile *a_pFile)
{
    if (m_bIsAssetFile) {
        if (m_pTRB)
            delete m_pTRB;
    }
    m_pTRB = new TTRB();
    if (m_pTRB->Load(a_pFile, 0) != 0)
        return TFALSE;
    return LoadTRB();
}

TModelInstance *TModel::CreateInstance()
{
    TModelInstance *pInstance = new TModelInstance(this);
    if (pInstance) {
        if (m_pSkeleton == TNULL ||
            (pInstance->m_pSkeletonInstance = m_pSkeleton->CreateInstance(TTRUE)) != TNULL) {
            m_iNumInstances++;
            return pInstance;
        }
        delete pInstance;
    }
    return TNULL;
}

TINT TModelCollisionData::Unk7F17CF58(TINT a_iFace)
{
    TINT iNumGroups = m_vecCollGroups.Size();
    TINT iNumFaces = 0;
    for (TINT i = 0; i < iNumGroups; i++) {
        iNumFaces += m_vecCollGroups[i].uiNumFaces;
        if (a_iFace < iNumFaces)
            return i;
    }
    return 0;
}

void TModelCollisionData::CollGroupVector::Clear()
{
    for (TINT i = 0; i < m_iNumElements; i++)
        (*this)[i].~CollGroup();
    m_iNumElements = 0;
}

TModelCollisionData::S1Vector::Iterator TModelCollisionData::S1Vector::Erase(Iterator a_itFrom, Iterator a_itTo)
{
    TINT iFrom = a_itFrom.m_iIndex;
    TINT iTo = a_itTo.m_iIndex;
    for (TINT i = iFrom; i < iTo; i++)
        (*this)[i].~S1();
    TUtil::MemMove(&((S1 *)m_poElements)[iFrom], &((S1 *)m_poElements)[iTo], (m_iNumElements - iTo) * sizeof(S1));
    m_iNumElements -= a_itTo.m_iIndex - a_itFrom.m_iIndex;
    return Iterator(a_itFrom.m_iIndex, this);
}

void TModelCollisionData::S1Vector::SetSize(TINT a_iNewSize)
{
    if (a_iNewSize < m_iNumElements)
        Erase(Iterator(a_iNewSize, this), Iterator(m_iNumElements, this));
    else if (a_iNewSize > m_iAllocSize)
        Reallocate(a_iNewSize, sizeof(S1));
    for (TINT i = m_iNumElements; i < a_iNewSize; i++)
        new (&(*this)[i]) S1();
    m_iNumElements = a_iNewSize;
}
