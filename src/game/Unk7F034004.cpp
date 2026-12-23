// Registers classes ASysShaderHAL, ASysMaterialHAL and ASysMeshHAL.
// Partly decompiled: some class layouts may still be placeholders of the right size.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"
#include "toshi/TRenderInterface.h"
#include "toshi/TMatrix44.h"
#include "toshi/TIndexPoolResourceInterface.h"
#include "toshi/TVertexPoolResource.h"
#include "toshi/TMesh.h"
#include "game/ASysShaderHAL.h"
#include "game/GXColor.h"
#include "game/TUnk7F18585C.h"
#include "toshi/TIndexPoolResource.h"
#include "toshi/TRenderPacket.h"
#include "toshi/TRenderContext.h"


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
    TUnk7F18585C *pTexture = (TUnk7F18585C *)m_pTextures[0];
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

inline void ASysMeshHAL::SetZBias(TINT a_iZBias)
{
}
