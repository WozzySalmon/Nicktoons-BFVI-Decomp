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

class TTRB;
struct TTMD;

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

    TUINT8 m_aUnk[0xD8];
    TTRB *m_pTRB;          // 0xD8
    TBOOL m_bIsAssetFile;  // 0xDC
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
        FLAG_UNK4 = 1 << 4,
        FLAG_UNK5 = 1 << 5,
        FLAG_HAS_WORLDPLANES = 1 << 6,
        FLAG_HAS_GUARDWORLDPLANES = 1 << 7,
    };

    virtual ~TRenderContext();
    virtual void SetModelViewMatrix(const TMatrix44 &a_rMatrix) __asm__("fn_7F17DF54");
    virtual void SetWorldViewMatrix(const TMatrix44 &a_rMatrix) __asm__("fn_7F17DFDC");
    virtual void Update() = 0;

    void SetCameraMode(TINT a_eMode);
    void SetDirty(TBOOL a_bDirty);

    TRenderInterface *m_pRenderer; // 0x000
    TUINT32 m_eFlags;              // 0x004
    TUINT32 m_uiClipFlags;         // 0x008
    TINT m_iUnkClip;               // 0x00C
    TINT m_eCameraMode;            // 0x010
    TUINT8 m_aUnk14[0x3B4];        // 0x014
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
