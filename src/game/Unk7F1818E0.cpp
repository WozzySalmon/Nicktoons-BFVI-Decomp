// Stub written by tools/gen_class_stubs.py: only the registration of
// class TIndexFactoryResource: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"
#include "toshi/TPlane.h"
#include "toshi/TViewport.h"
#include "toshi/TIndexPoolResourceInterface.h"

class TIndexFactoryFormat;
class TIndexFactoryResourceInterface;
class TIndexPoolResource {
public:
    static TClass ms_oClass;
};

class TRenderInterface {
public:
    TIndexPoolResourceInterface *CreateResource(const TClass *a_pClass, const TCHAR *a_szName,
                                                TIndexFactoryResourceInterface *a_pParent)
        __asm__("fn_7F17EC9C");
};

class TIndexFactoryResourceInterface : public TObject {
public:
    virtual ~TIndexFactoryResourceInterface();
    virtual TBOOL Create(TIndexFactoryFormat *a_pIndexFormat, TUINT16 a_uiMaxStaticIndices, TUINT32 a_uiFlags) __asm__("fn_7F17C5AC");
    TIndexPoolResourceInterface *CreatePool(TUINT16 a_uiMaxStaticIndices, TUINT32 a_uiFlags) __asm__("fn_7F17C5E0");
    static TClass ms_oClass;
};

class TIndexFactoryResource : public TIndexFactoryResourceInterface {
    TDECLARE_CLASS();

public:
    virtual ~TIndexFactoryResource();
    virtual TBOOL Create(TIndexFactoryFormat *a_pIndexFormat, TUINT16 a_uiMaxStaticIndices, TUINT32 a_uiFlags);

    TIndexFactoryResource() __asm__("fn_7F183094");

    TRenderInterface *GetRenderer() const __asm__("GetRenderer__C9TResource");
    TIndexPoolResourceInterface *CreatePoolResource(TUINT16 a_uiMaxStaticIndices, TUINT16 a_uiFlags);

    TUINT8 m_aUnk[0x38];
};

TClass *TIndexFactoryResource::GetClass() const { return &ms_oClass; }
TObject *TIndexFactoryResource::CreateTObject() { return (TObject *)new TIndexFactoryResource(); }
TObject *TIndexFactoryResource::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) TIndexFactoryResource(); }
void TIndexFactoryResource::InitialiseClass() {}
void TIndexFactoryResource::DeinitialiseClass() {}
TClass TIndexFactoryResource::ms_oClass("TIndexFactoryResource", &TIndexFactoryResourceInterface::ms_oClass, TIndexFactoryResource::CreateTObject, TIndexFactoryResource::CreateTObjectInPlace,
                       TIndexFactoryResource::InitialiseClass, TIndexFactoryResource::DeinitialiseClass, 0x10000,
                       sizeof(TIndexFactoryResource), 4);

TIndexFactoryResource::~TIndexFactoryResource() {}

TBOOL TIndexFactoryResource::Create(TIndexFactoryFormat *a_pIndexFormat, TUINT16 a_uiMaxStaticIndices, TUINT32 a_uiFlags)
{
    return TIndexFactoryResourceInterface::Create(a_pIndexFormat, a_uiMaxStaticIndices, a_uiFlags);
}

TIndexPoolResourceInterface *TIndexFactoryResource::CreatePoolResource(TUINT16 a_uiMaxStaticIndices,
                                                                        TUINT16 a_uiFlags)
{
    TIndexPoolResourceInterface *pPool = GetRenderer()->CreateResource(&TIndexPoolResource::ms_oClass, TNULL, this);
    pPool->Create(this, a_uiMaxStaticIndices, a_uiFlags);
    CreatePool(a_uiMaxStaticIndices, a_uiFlags);
    return pPool;
}

TFLOAT TViewport::GetX() { return m_pRenderCtx->m_oParams.fX; }
TFLOAT TViewport::GetY() { return m_pRenderCtx->m_oParams.fY; }
TFLOAT TViewport::GetWidth() { return m_pRenderCtx->m_oParams.fWidth; }
TFLOAT TViewport::GetHeight() { return m_pRenderCtx->m_oParams.fHeight; }
TFLOAT TViewport::GetMinZ() { return m_pRenderCtx->m_oParams.fMinZ; }
TFLOAT TViewport::GetMaxZ() { return m_pRenderCtx->m_oParams.fMaxZ; }

void TViewport::GetBackgroundColor(TUINT8 &a_cR, TUINT8 &a_cG, TUINT8 &a_cB, TUINT8 &a_cA)
{
    a_cR = m_aColour[0];
    a_cG = m_aColour[1];
    a_cB = m_aColour[2];
    a_cA = m_aColour[3];
}

TBOOL TViewport::EnableDefaultBeginRender(TBOOL a_bEnable)
{
    TBOOL bOld = m_aUnk14;
    m_aUnk14 = a_bEnable;
    return bOld;
}

struct TUnk7F1820B0Plane {
    TPlane m_oPlane;
    TINT m_iUnk10;
    TUINT8 m_aUnk14[0xC];
    TUnk7F1820B0Plane() : m_iUnk10(0) {}
};

class TUnk7F1820B0 {
public:
    TUnk7F1820B0();

    TUINT8 m_aUnk00[0x10];
    TUnk7F1820B0Plane m_aPlanes[6];
    TUnk7F1820B0Plane *m_apPlanes[6];
    TINT m_iCount;
};

TUnk7F1820B0::TUnk7F1820B0() : m_iCount(0) {}
