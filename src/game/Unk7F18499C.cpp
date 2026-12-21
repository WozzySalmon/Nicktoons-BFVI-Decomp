// Stub written by tools/gen_class_stubs.py: only the registration of
// class TRenderGCInterface: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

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
    virtual ~TRenderContext();
    virtual void SetModelViewMatrix(const void *a_pMatrix) __asm__("fn_7F17DF54");
    virtual void SetWorldViewMatrix(const void *a_pMatrix) __asm__("fn_7F17DFDC");
    virtual void Update() = 0;

    TUINT8 m_aUnk[0x3c8];
};

class TUnk7F2B3F60 : public TRenderContext {
public:
    virtual ~TUnk7F2B3F60();
    virtual void Update() __asm__("fn_7F184A08");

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
