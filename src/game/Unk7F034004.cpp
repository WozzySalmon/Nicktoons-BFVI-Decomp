// Stub written by tools/gen_class_stubs.py: only the registration of
// classes ASysShaderHAL, ASysMaterialHAL and ASysMeshHAL: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"
#include "toshi/TRenderInterface.h"
#include "toshi/TMatrix44.h"
#include "toshi/TIndexPoolResourceInterface.h"
#include "toshi/TVertexPoolResource.h"

class TRegMaterial;
class TRenderContext;
class TRenderPacket;
class TShader;
class TMaterial;
class ASysMaterial;
class ASysMesh;

class TUnk7F18585C {
public:
    TINT Unk7F185DE8(TINT a_iUnk0, TINT a_iUnk1);

    TUINT8 m_aUnk00[0x70]; // 0x00
    TINT m_iUnk70;         // 0x70
    TINT m_iUnk74;         // 0x74
};

class TIndexPoolResource : public TIndexPoolResourceInterface {
public:
    void *Unk7F1836F4();
};

class TOrderTable {
public:
    TOrderTable() __asm__("__11TOrderTable");
    ~TOrderTable();
    TBOOL Create(TShader *a_pShader, TINT a_iPriority) __asm__("Create__11TOrderTableP7TShaderi");
    TRegMaterial *RegisterMaterial(TMaterial *a_pMat) __asm__("RegisterMaterial__11TOrderTableP9TMaterial");
    void DeregisterMaterial(TRegMaterial *a_pRegMat) __asm__("DeregisterMaterial__11TOrderTableP12TRegMaterial");
    void Render() __asm__("Render__11TOrderTable");

    TUINT8 m_aUnk[0x14];
};

class TShader : public TObject {
public:
    TShader() __asm__("__7TShader");
    virtual ~TShader();
    virtual void OnDestroy();
    virtual void Flush();
    virtual void StartFlush() = 0;
    virtual void EndFlush() = 0;
    virtual TBOOL Create();
    virtual TBOOL Validate();
    virtual void Invalidate();
    virtual void *Unk7F033F60() = 0;
    virtual void Render(void *a_pRenderPacket) = 0;

    static TClass ms_oClass;

    TUINT32 m_State;        // 0x4
    TShader *m_pNextShader; // 0x8
};

class ASysShader : public TShader {
public:
    ASysShader() __asm__("fn_7F0337A8");
    virtual ~ASysShader();
    virtual void *Unk7F033F60() __asm__("fn_7F033F60");
    virtual ASysMaterial *CreateMaterial(const TCHAR *a_szName) = 0;
    virtual ASysMesh *CreateMesh(const TCHAR *a_szName) = 0;
    virtual TBOOL IsLightScattering() __asm__("fn_7F033F54");
    virtual void SetLightScattering(TBOOL a_bEnabled) __asm__("fn_7F033F5C");

    static TClass ms_oClass;

    TUINT32 m_uiUnkC; // 0xc
};

class TMaterial : public TObject {
public:
    virtual ~TMaterial();
    virtual void OnDestroy();
    virtual TBOOL Create();
    virtual void PreRender();
    virtual void PostRender();

    TUINT32 m_Flags;              // 0x4
    TShader *m_pShader;           // 0x8
    TRegMaterial *m_pRegMaterial; // 0xc
    TUINT32 m_iNumTex;            // 0x10
    TUnk7F18585C *m_pTextures[6]; // 0x14
    TCHAR m_szName[0x20];         // 0x2c
};

class ASysMaterial : public TMaterial {
public:
    ASysMaterial() __asm__("fn_7F03381C");
    virtual ~ASysMaterial();
    virtual TBOOL Create() __asm__("fn_7F033F8C");
    virtual TBOOL Create(TINT a_eBlendMode) __asm__("fn_7F033F6C");
    virtual void SetBlendMode(TINT a_eBlendMode) __asm__("fn_7F0338AC");
    static TClass ms_oClass;

    TUINT8 m_aUnk4C[0x10]; // 0x4c
    TINT m_eBlendMode;     // 0x5c
    TUINT8 m_aUnk60[0x10]; // 0x60
};

class TMesh : public TObject {
public:
    virtual ~TMesh();
    virtual TBOOL Validate();
    virtual void Invalidate();
    virtual TBOOL Create();
    virtual TBOOL Render();
    virtual void OnDestroy();

    TMaterial *m_pMaterial;  // 0x4
    TShader *m_pOwnerShader; // 0x8
    TUINT32 m_State;         // 0xc
};

class ASysMesh : public TMesh {
public:
    ASysMesh() __asm__("fn_7F0338B4");
    virtual ~ASysMesh();
    virtual TBOOL Validate() __asm__("fn_7F033984");
    virtual void Invalidate() __asm__("fn_7F033A44");
    virtual TBOOL CreatePools(TUINT32 a_eFlags, TUINT16 a_uiMaxVertices, TUINT16 a_uiMaxIndices) __asm__("fn_7F033A88");
    virtual TBOOL Create(void *a_pUnk, const TCHAR *a_szName) __asm__("fn_7F033AE0");
    virtual TBOOL Lock(void *a_pLockBuffer) __asm__("fn_7F033CC0");
    virtual void Unlock(TUINT16 a_uiNumVertices, TUINT16 a_uiNumIndices) __asm__("fn_7F033D50");
    virtual void *GetVertexPool() __asm__("fn_7F033DEC");
    virtual void *GetIndexPool() __asm__("fn_7F033DF4");
    virtual void SetZBias(TINT a_iZBias) = 0;
    static TClass ms_oClass;

    TUINT8 m_aUnk10[0x24]; // 0x10
};

class ASysShaderHAL : public ASysShader {
    TDECLARE_CLASS();

public:
    ASysShaderHAL();
    virtual ~ASysShaderHAL();

    virtual void OnDestroy();
    virtual void Flush();
    virtual void StartFlush();
    virtual void EndFlush();
    virtual TBOOL Create();
    virtual TBOOL Validate();
    virtual void Invalidate();
    virtual void Render(void *a_pRenderPacket);
    virtual ASysMaterial *CreateMaterial(const TCHAR *a_szName);
    virtual ASysMesh *CreateMesh(const TCHAR *a_szName);

    TOrderTable m_oOrderTable0; // 0x10
    TOrderTable m_oOrderTable1; // 0x24
    TOrderTable m_oOrderTable2; // 0x38
    TOrderTable m_oOrderTable3; // 0x4c
};

class ASysMaterialHAL : public ASysMaterial {
    TDECLARE_CLASS();

public:
    ASysMaterialHAL() __asm__("fn_7F0346F8");
    virtual ~ASysMaterialHAL();
    virtual void PreRender();
    virtual void PostRender();
    virtual TBOOL Create(TINT a_eBlendMode);
    virtual void SetBlendMode(TINT a_eBlendMode);
    void SetOrderTable(TOrderTable *a_pOrderTable);

    TOrderTable *m_pAssignedOrderTable; // 0x70
    TUINT8 m_aUnk74[0xc];               // 0x74
};

class ASysMeshHAL : public ASysMesh {
    TDECLARE_CLASS();

public:
    ASysMeshHAL() __asm__("fn_7F034A64");
    virtual ~ASysMeshHAL();
    virtual TBOOL Render();
    virtual void Unlock(TUINT16 a_uiNumVertices, TUINT16 a_uiNumIndices);
    virtual void SetZBias(TINT a_iZBias);

    TUINT8 m_aUnk34[0x14]; // 0x34
};

class TRegMaterial {
public:
    TRenderPacket *AddRenderPacket(TMesh *a_pMesh) __asm__("AddRenderPacket__12TRegMaterialP5TMesh");
};

class TRenderContext {
public:
    TUINT8 m_aUnk00[0x50];     // 0x00
    TMatrix44 m_oModelViewMatrix; // 0x50
};

class TRenderPacket {
public:
    void SetModelViewMatrix(const TMatrix44 &a_rMatrix) __asm__("SetModelViewMatrix__13TRenderPacketRC9TMatrix44");

    TRenderPacket *m_pNextPacket; // 0x00
    TUINT8 m_aUnk04[4];           // 0x04
    TMesh *m_pMesh;               // 0x08
    TUINT8 m_aUnk0C[4];           // 0x0c
    TMatrix44 m_oModelViewMatrix; // 0x10
};

struct GXColor {
    TUINT8 r, g, b, a;
};

struct TUnk30 {
    TFLOAT m_af[3][4];
};

union GXFIFOData {
    TFLOAT m_fValue;
    TUINT32 m_uiValue;
    TUINT16 m_usValue;
};

struct GXFIFO {
    TUINT8 m_aUnk[0x8000];
    GXFIFOData m_oData;
};

void fn_8003E334(TINT a_iType, TFLOAT a_fStartZ, TFLOAT a_fEndZ, TFLOAT a_fNearZ, TFLOAT a_fFarZ,
                 GXColor a_oColour) __asm__("fn_8003E334");
void fn_8003E6C0(TINT a_iValue) __asm__("fn_8003E6C0");
void fn_8003E74C(TINT a_iValue) __asm__("fn_8003E74C");
void fn_8003E718(TINT a_i0, TINT a_i1, TINT a_i2) __asm__("fn_8003E718");
void fn_8003E66C(TINT a_i0, TINT a_i1, TINT a_i2, TINT a_i3) __asm__("fn_8003E66C");
extern TINT lbl_8013515C __asm__("lbl_8013515C");
extern TINT lbl_80135158 __asm__("lbl_80135158");

void fn_8003E880(TINT a_i0, TINT a_i1) __asm__("fn_8003E880");
void fn_8003BAF4(TINT a_i0) __asm__("fn_8003BAF4");
void fn_8003E0A0(TINT a_i0, TINT a_i1, TINT a_i2, TINT a_i3, TINT a_i4) __asm__("fn_8003E0A0");
void fn_8003A55C() __asm__("fn_8003A55C");
void fn_80039CD4(TINT a_i0, TINT a_i1) __asm__("fn_80039CD4");
void fn_8003A594(TINT a_i0, TINT a_i1, TINT a_i2, TINT a_i3, TINT a_i4) __asm__("fn_8003A594");
void fn_8003C930(TINT a_i0) __asm__("fn_8003C930");
void fn_8003C96C(TINT a_i0, TINT a_i1, TINT a_i2, TINT a_i3, TINT a_i4, TINT a_i5, TINT a_i6)
    __asm__("fn_8003C96C");
void fn_8003DCDC(TINT a_i0, TINT a_i1) __asm__("fn_8003DCDC");
void fn_8003E30C(TINT a_i0) __asm__("fn_8003E30C");
void fn_8003B04C(TINT a_i0) __asm__("fn_8003B04C");
void fn_8003ADCC(TINT a_i0, TINT a_i1, TINT a_i2, TINT a_i3, TINT a_i4, TINT a_i5) __asm__("fn_8003ADCC");
void fn_8003E170(TINT a_i0, TINT a_i1, TINT a_i2, TINT a_i3) __asm__("fn_8003E170");
void fn_8003AD78(TINT a_i0, void *a_p1, TINT a_i2) __asm__("fn_8003AD78");
void fn_8003B8D4(TINT a_i0, TINT a_i1, TINT a_i2) __asm__("fn_8003B8D4");
void fn_8003EB54(TUnk30 *a_p0, TINT a_i1) __asm__("fn_8003EB54");
void fn_7F1855A4(TUnk30 *a_pOut, const TMatrix44 *a_pMatrix) __asm__("fn_7F1855A4");

TClass *ASysShaderHAL::GetClass() const { return &ms_oClass; }
TObject *ASysShaderHAL::CreateTObject() { return (TObject *)new ASysShaderHAL(); }
TObject *ASysShaderHAL::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ASysShaderHAL(); }
void ASysShaderHAL::InitialiseClass() {}
void ASysShaderHAL::DeinitialiseClass() {}
TClass ASysShaderHAL::ms_oClass("ASysShaderHAL", &ASysShader::ms_oClass, ASysShaderHAL::CreateTObject, ASysShaderHAL::CreateTObjectInPlace,
                       ASysShaderHAL::InitialiseClass, ASysShaderHAL::DeinitialiseClass, 0x10000,
                       sizeof(ASysShaderHAL), 4);

TClass *ASysMaterialHAL::GetClass() const { return &ms_oClass; }
TObject *ASysMaterialHAL::CreateTObject() { return (TObject *)new ASysMaterialHAL(); }
TObject *ASysMaterialHAL::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ASysMaterialHAL(); }
void ASysMaterialHAL::InitialiseClass() {}
void ASysMaterialHAL::DeinitialiseClass() {}
TClass ASysMaterialHAL::ms_oClass("ASysMaterialHAL", &ASysMaterial::ms_oClass, ASysMaterialHAL::CreateTObject, ASysMaterialHAL::CreateTObjectInPlace,
                       ASysMaterialHAL::InitialiseClass, ASysMaterialHAL::DeinitialiseClass, 0x10000,
                       sizeof(ASysMaterialHAL), 16);

TClass *ASysMeshHAL::GetClass() const { return &ms_oClass; }
TObject *ASysMeshHAL::CreateTObject() { return (TObject *)new ASysMeshHAL(); }
TObject *ASysMeshHAL::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ASysMeshHAL(); }
void ASysMeshHAL::InitialiseClass() {}
void ASysMeshHAL::DeinitialiseClass() {}
TClass ASysMeshHAL::ms_oClass("ASysMeshHAL", &ASysMesh::ms_oClass, ASysMeshHAL::CreateTObject, ASysMeshHAL::CreateTObjectInPlace,
                       ASysMeshHAL::InitialiseClass, ASysMeshHAL::DeinitialiseClass, 0x10000,
                       sizeof(ASysMeshHAL), 4);

ASysShaderHAL::ASysShaderHAL()
{
}

ASysShaderHAL::~ASysShaderHAL()
{
}

TBOOL ASysShaderHAL::Create()
{
    m_oOrderTable0.Create(this, -1000);
    m_oOrderTable1.Create(this, 4500);
    m_oOrderTable2.Create(this, 4501);
    m_oOrderTable3.Create(this, -4490);
    return TShader::Create();
}

void ASysShaderHAL::OnDestroy()
{
    TShader::OnDestroy();
}

TBOOL ASysShaderHAL::Validate()
{
    return TShader::Validate();
}

void ASysShaderHAL::Invalidate()
{
    if (m_State & 2) {
        TShader::Invalidate();
    }
}

ASysMesh *ASysShaderHAL::CreateMesh(const TCHAR *a_szName)
{
    Validate();
    ASysMeshHAL *pMesh = new ASysMeshHAL();
    pMesh->m_pOwnerShader = this;
    return pMesh;
}

ASysMaterial *ASysShaderHAL::CreateMaterial(const TCHAR *a_szName)
{
    Validate();
    ASysMaterialHAL *pMaterial = new ASysMaterialHAL();
    pMaterial->m_pShader = this;
    return pMaterial;
}

void ASysShaderHAL::Flush()
{
    TRenderInterface::GetSingleton()->GetCurrentContext();
    m_oOrderTable0.Render();
    m_oOrderTable1.Render();
    fn_8003E74C(1);
}

void ASysShaderHAL::StartFlush()
{
    lbl_80135158 = 1;
    fn_8003E718(1, 3, 0);
    fn_8003E6C0(1);
    fn_8003E880(1, 0);
    fn_8003BAF4(0);
    fn_8003E0A0(6, 1, 1, 0, 0);
    fn_8003A55C();
    fn_80039CD4(9, 3);
    fn_80039CD4(0xB, 3);
    fn_80039CD4(0xD, 3);
    fn_8003A594(0, 9, 1, 4, 0);
    fn_8003A594(0, 0xB, 1, 5, 0);
    fn_8003A594(0, 0xD, 1, 4, 0);
    TRenderInterface::GetSingleton()->GetCurrentContext();
    fn_8003E66C(1, 4, 5, 0xF);
    fn_8003C930(1);
    fn_8003C96C(0, 0, 1, 1, 0, 0, 2);
    fn_8003C96C(2, 0, 1, 1, 0, 0, 2);
}

void ASysShaderHAL::Render(void *a_pRenderPacket)
{
    TRenderPacket *pPacket = (TRenderPacket *)a_pRenderPacket;
    ASysMesh *pMesh = static_cast<ASysMesh *>(pPacket->m_pMesh);
    TRenderInterface::GetSingleton()->GetCurrentContext();

    TUnk30 oModelView;
    TVertexPoolResource *pVertexPool = static_cast<TVertexPoolResource *>(pMesh->GetVertexPool());
    TIndexPoolResource *pIndexPool = static_cast<TIndexPoolResource *>(pMesh->GetIndexPool());

    TUINT8 *pStream0 = pVertexPool->Unk7F187318(0);
    TUINT8 *pStream1 = pVertexPool->Unk7F187318(1);
    TUINT8 *pStream2 = pVertexPool->Unk7F187318(2);
    fn_8003AD78(9, pStream0, 0xC);
    fn_8003AD78(0xB, pStream1, 4);
    fn_8003AD78(0xD, pStream2, 8);
    fn_7F1855A4(&oModelView, &pPacket->m_oModelViewMatrix);
    fn_8003EB54(&oModelView, 0);
    fn_8003B8D4(0x98, 0, pIndexPool->m_uiNumIndices);

    TUINT8 *pIndices = (TUINT8 *)pIndexPool->Unk7F1836F4();
    GXFIFO *pFIFO = (GXFIFO *)0xCC000000;
    TUINT32 i = 0;
    while (i < pIndexPool->m_uiNumIndices) {
        pFIFO->m_oData.m_usValue = pIndices[0];
        i++;
        pFIFO->m_oData.m_usValue = pIndices[1];
        pFIFO->m_oData.m_usValue = pIndices[2];
        pIndices += 3;
    }
}

void ASysShaderHAL::EndFlush()
{
    GXColor oColour = { 0, 0, 0, 0 };
    fn_8003E334(0, 0.0f, 1.0f, 0.1f, 1.0f, oColour);
    fn_8003E6C0(1);
    fn_8003E74C(1);
    fn_8003E718(1, 3, 1);
    fn_8003E66C(1, 4, 5, 0xF);
}

ASysMaterialHAL::ASysMaterialHAL()
    : m_pAssignedOrderTable(TNULL)
{
}

ASysMaterialHAL::~ASysMaterialHAL()
{
    SetOrderTable(TNULL);
}

TBOOL ASysMaterialHAL::Create(TINT a_eBlendMode)
{
    SetBlendMode(a_eBlendMode);
    return TMaterial::Create();
}

void ASysMaterialHAL::SetBlendMode(TINT a_eBlendMode)
{
    switch (a_eBlendMode) {
    case 0:
        SetOrderTable(&((ASysShaderHAL *)m_pShader)->m_oOrderTable0);
        break;
    case 3:
        SetOrderTable(&((ASysShaderHAL *)m_pShader)->m_oOrderTable2);
        break;
    case 5:
        SetOrderTable(&((ASysShaderHAL *)m_pShader)->m_oOrderTable3);
        break;
    default:
        SetOrderTable(&((ASysShaderHAL *)m_pShader)->m_oOrderTable1);
        break;
    }
    ASysMaterial::SetBlendMode(a_eBlendMode);
}

void ASysMaterialHAL::SetOrderTable(TOrderTable *a_pOrderTable)
{
    TOrderTable *pOrderTable = m_pAssignedOrderTable;

    if (a_pOrderTable != pOrderTable) {
        if (pOrderTable)
            pOrderTable->DeregisterMaterial(m_pRegMaterial);
        if (a_pOrderTable)
            a_pOrderTable->RegisterMaterial(this);
        m_pAssignedOrderTable = a_pOrderTable;
    }
}

void ASysMaterialHAL::PreRender()
{
    TUnk7F18585C *pTexture = m_pTextures[0];
    lbl_80135158 = 1;

    if (pTexture) {
        fn_8003DCDC(0, 0);
        fn_8003E30C(1);
        pTexture->Unk7F185DE8(0, 0);
        fn_8003B04C(1);
        fn_8003ADCC(0, 1, 4, 0x3C, 0, 0x7D);
    } else {
        fn_8003B04C(0);
        fn_8003E30C(1);
        fn_8003E170(0, 0xFF, 0xFF, 4);
        fn_8003DCDC(0, 4);
    }

    fn_8003E66C(1, 4, 5, 0xF);
    switch (m_eBlendMode) {
    case 0:
        if (!pTexture)
            fn_8003E74C(1);
        else if (pTexture->m_iUnk70 == 5)
            fn_8003E74C(0);
        else if (pTexture->m_iUnk70 == 6)
            fn_8003E74C(0);
        else if (pTexture->m_iUnk74 != 2)
            fn_8003E74C(1);
        else if (pTexture->m_iUnk70 == 8)
            fn_8003E74C(0);
        else if (pTexture->m_iUnk70 == 9)
            fn_8003E74C(0);
        else if (pTexture->m_iUnk70 == 10)
            fn_8003E74C(0);
        else
            fn_8003E74C(1);
        break;
    case 1:
        fn_8003E74C(0);
        break;
    case 2:
        fn_8003E74C(0);
        break;
    case 3:
        fn_8003E74C(0);
        fn_8003E66C(1, 4, 1, 1);
        break;
    case 4:
        fn_8003E74C(0);
        break;
    case 5:
        fn_8003E74C(0);
        break;
    }
}

void ASysMaterialHAL::PostRender()
{
}

ASysMeshHAL::ASysMeshHAL()
{
}

ASysMeshHAL::~ASysMeshHAL() {}

TBOOL ASysMeshHAL::Render()
{
    if (lbl_8013515C != 1) {
        TRenderContext *pContext = TRenderInterface::GetSingleton()->GetCurrentContext();
        TRegMaterial *pRegMaterial = m_pMaterial->m_pRegMaterial;
        TRenderPacket *pPacket = pRegMaterial->AddRenderPacket(this);
        pPacket->SetModelViewMatrix(pContext->m_oModelViewMatrix);
    }
    return TTRUE;
}

void ASysMeshHAL::Unlock(TUINT16 a_uiNumVertices, TUINT16 a_uiNumIndices)
{
    ASysMesh::Unlock(a_uiNumVertices, a_uiNumIndices);
}

void ASysMeshHAL::SetZBias(TINT a_iZBias)
{
}
