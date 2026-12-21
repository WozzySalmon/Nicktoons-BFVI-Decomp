// Stub written by tools/gen_class_stubs.py: only the registration of
// class TRenderGCInterface: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"
#include "toshi/TPlane.h"

class TRenderInterface : public TObject {
public:
    struct DisplayParams;

    TBOOL Update(TFLOAT a_fDeltaTime) __asm__("fn_7F17EBE4");
    TBOOL DestroyDisplay() __asm__("fn_7F17EBD4");
    void ConnectDefaultViewportHandlers(void *a_pViewport) __asm__("ConnectDefaultViewportHandlers__16TRenderInterfacePv");

    TUINT8 m_aUnk04[0x10];
    TBOOL m_bDisplayCreated;
    TUINT8 m_aUnk18[0x678];

    static TClass ms_oClass;
};

class TRenderDisplayMode;
class TRenderDevice;

struct TRenderGCMode {
    TUINT32 m_ui00;
    TUINT32 m_ui04;
    TUINT32 m_ui08;
    TUINT32 m_ui0C;
    TUINT32 m_ui10;
};

struct TRenderGCList {
    void *m_pNext;
    void *m_pPrev;
};

class TRenderGCInterface : public TRenderInterface {
    TDECLARE_CLASS();

public:
    TRenderGCInterface() __asm__("fn_7F184FE8");

    virtual TINT CreateDisplay(const DisplayParams *a_pParams);
    virtual TINT Update(TFLOAT a_fDeltaTime);
    virtual TRenderDevice *GetCurrentDevice();
    virtual TRenderDisplayMode *GetCurrentDisplayParams();
    virtual void *CreateCapture();
    virtual void ConnectDefaultViewportHandlers(void *a_pViewport);
    virtual void CreateDebugText();
    virtual void DestroyDebugText();
    void Unk7F18522C();

    TRenderGCMode m_oMode6A0;
    void *m_pUnk6A4;
    TRenderGCList m_oOrderTables;
};

class TRenderContext {
public:
    struct VIEWPORTPARAMS {
        TFLOAT fX;
        TFLOAT fY;
        TFLOAT fWidth;
        TFLOAT fHeight;
        TFLOAT fMinZ;
        TFLOAT fMaxZ;
    };

    struct PROJECTIONPARAMS {
        struct FLOATPAIR {
            TFLOAT x;
            TFLOAT y;
        };

        FLOATPAIR m_Centre;
        FLOATPAIR m_Proj;
        TFLOAT m_fNearClip;
        TFLOAT m_fFarClip;
    };

    enum { NUM_PLANES = 6 };

    virtual ~TRenderContext();
    virtual void SetModelViewMatrix(const void *a_pMatrix) __asm__("fn_7F17DF54");
    virtual void SetWorldViewMatrix(const void *a_pMatrix) __asm__("fn_7F17DFDC");
    virtual void Update() = 0;

    TUINT8 m_aUnk00[0x14];
    VIEWPORTPARAMS m_oParams;
    PROJECTIONPARAMS m_ProjParams;
    TUINT8 m_aUnk44[0x16C];
    TPlane m_aFrustumPlanes[NUM_PLANES];
    TUINT8 m_aUnk210[0x1B8];
};

class TUnk7F2B3F60 : public TRenderContext {
public:
    virtual ~TUnk7F2B3F60();
    virtual void Update() __asm__("fn_7F184A08");
    void Unk7F184BD8();

    TUINT8 m_aUnk[0x44];
};

class TUnk7F2BD170 {
public:
    TUnk7F2BD170() __asm__("fn_7F192AB8");

    TUINT8 m_aUnk[0x1c];
};

struct TDisplayConfig {
    TUINT8 m_aUnk00[0x18];
    TUINT16 m_uUnk18;
    TUINT8 m_aUnk1A[2];
    TUINT16 m_uUnk1C;
    TUINT8 m_aUnk1E[6];
};

extern TDisplayConfig lbl_800AD4F0 __asm__("lbl_800AD4F0");
extern void fn_8003B4AC() __asm__("fn_8003B4AC");

TClass *TRenderGCInterface::GetClass() const { return &ms_oClass; }
TObject *TRenderGCInterface::CreateTObject() { return (TObject *)new TRenderGCInterface(); }
TObject *TRenderGCInterface::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) TRenderGCInterface(); }
void TRenderGCInterface::InitialiseClass() {}
void TRenderGCInterface::DeinitialiseClass() {}
TClass TRenderGCInterface::ms_oClass("TRenderGCInterface", &TRenderInterface::ms_oClass, TRenderGCInterface::CreateTObject, TRenderGCInterface::CreateTObjectInPlace,
                       TRenderGCInterface::InitialiseClass, TRenderGCInterface::DeinitialiseClass, 0x10000,
                       sizeof(TRenderGCInterface), 16);

TUnk7F2B3F60::~TUnk7F2B3F60() {}

TINT TRenderGCInterface::CreateDisplay(const DisplayParams *a_pParams)
{
    m_oMode6A0.m_ui04 = lbl_800AD4F0.m_uUnk1C;
    m_oMode6A0.m_ui00 = lbl_800AD4F0.m_uUnk18;
    m_bDisplayCreated = TTRUE;
    return 1;
}

TINT TRenderGCInterface::Update(TFLOAT a_fDeltaTime)
{
    TRenderInterface::Update(a_fDeltaTime);
    return 1;
}

TRenderDevice *TRenderGCInterface::GetCurrentDevice() { return TNULL; }

TRenderDisplayMode *TRenderGCInterface::GetCurrentDisplayParams()
{
    return (TRenderDisplayMode *)&m_oMode6A0;
}

void *TRenderGCInterface::CreateCapture()
{
    return new TUnk7F2BD170;
}

void TRenderGCInterface::ConnectDefaultViewportHandlers(void *a_pViewport)
{
    TRenderInterface::ConnectDefaultViewportHandlers(a_pViewport);
}

void TRenderGCInterface::CreateDebugText() {}

void TRenderGCInterface::DestroyDebugText() {}

void TRenderGCInterface::Unk7F18522C()
{
    fn_8003B4AC();
}

void TUnk7F2B3F60::Unk7F184BD8()
{
    const PROJECTIONPARAMS &rProjParams = m_ProjParams;
    const VIEWPORTPARAMS &rViewportParams = m_oParams;
    TFLOAT fVal1 = 1.0f / rProjParams.m_Proj.x;
    TFLOAT fVal2 = 1.0f / rProjParams.m_Proj.y;
    TVector4 vec1(-rProjParams.m_Centre.x * fVal1, -rProjParams.m_Centre.y * fVal2, 1.0f, 0.0f);
    TVector4 vec2((rViewportParams.fWidth - rProjParams.m_Centre.x) * fVal1,
                  -rProjParams.m_Centre.y * fVal2, 1.0f, 0.0f);
    TVector4 vec3(-rProjParams.m_Centre.x * fVal1,
                  (rViewportParams.fHeight - rProjParams.m_Centre.y) * fVal2, 1.0f, 0.0f);
    TVector4 vec4((rViewportParams.fWidth - rProjParams.m_Centre.x) * fVal1,
                  (rViewportParams.fHeight - rProjParams.m_Centre.y) * fVal2, 1.0f, 0.0f);

    m_aFrustumPlanes[0].AsVector4().CrossProduct(vec1, vec3);
    m_aFrustumPlanes[1].AsVector4().CrossProduct(vec4, vec2);
    m_aFrustumPlanes[2].AsVector4().CrossProduct(vec2, vec1);
    m_aFrustumPlanes[3].AsVector4().CrossProduct(vec3, vec4);
    m_aFrustumPlanes[0].m_Normal.Normalize();
    m_aFrustumPlanes[1].m_Normal.Normalize();
    m_aFrustumPlanes[2].m_Normal.Normalize();
    m_aFrustumPlanes[3].m_Normal.Normalize();
    m_aFrustumPlanes[4].AsVector4().Set(0.0f, 0.0f, -1.0f, -rProjParams.m_fNearClip);
    m_aFrustumPlanes[5].AsVector4().Set(0.0f, 0.0f, 1.0f, rProjParams.m_fFarClip);
}
