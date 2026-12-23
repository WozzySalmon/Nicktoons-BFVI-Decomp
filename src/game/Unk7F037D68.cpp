// Registers classes ASkinShaderHAL, ASkinMaterialHAL and ASkinMeshHAL.
// Partly decompiled: some class layouts may still be placeholders of the right size.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"
#include "toshi/TSingleton.h"
#include "toshi/TMatrix44.h"
#include "toshi/TVector4.h"
#include "toshi/TVector3.h"
#include "toshi/TMesh.h"
#include "toshi/TMaterial.h"
#include "toshi/TShader.h"
#include "toshi/TRenderInterface.h"
#include "toshi/TViewport.h"
#include "game/ASkinShaderHAL.h"
#include "game/GXColor.h"
#include "toshi/TRenderPacket.h"


class TUnkMeshEntry {
public:
    TUINT32 m_uiUnk00;
    TUINT32 m_uiUnk04;
    TUINT8 m_aUnk08[0x10];
};

class TUnkMeshData {
public:
    TUINT8 m_aUnk00[0xC];
    TUnkMeshEntry *m_pEntries;
    TINT m_iCount;
};

extern TMatrix44 lbl_800CFD90 __asm__("_9TMatrix44.IDENTITY");
TMatrix44 s_oSkinMatrix __asm__("lbl_800CB0C0") = lbl_800CFD90;

void fn_8003E6C0(TINT a_iValue) __asm__("fn_8003E6C0");
void fn_8003E880(TINT a_i0, TINT a_i1) __asm__("fn_8003E880");
void fn_8003E6EC(TINT a_iValue) __asm__("fn_8003E6EC");
void fn_8003E718(TINT a_i0, TINT a_i1, TINT a_i2) __asm__("fn_8003E718");
void fn_8003E66C(TINT a_i0, TINT a_i1, TINT a_i2, TINT a_i3) __asm__("fn_8003E66C");
void fn_8003C848(TINT a_iType, GXColor a_oColour) __asm__("fn_8003C848");
void fn_8003E30C(TINT a_i0) __asm__("fn_8003E30C");
void fn_8003B04C(TINT a_i0) __asm__("fn_8003B04C");
void fn_8003E0A0(TINT a_i0, TINT a_i1, TINT a_i2, TINT a_i3, TINT a_i4) __asm__("fn_8003E0A0");
void fn_80013F34(TUINT32 a_ui0, TUINT32 a_ui1) __asm__("fn_80013F34");

class ASkinMaterialHAL : public ASkinMaterial {
    TDECLARE_CLASS();

public:
    ASkinMaterialHAL();
    virtual void OnDestroy();
    virtual void PreRender() __asm__("fn_7F038550");
    virtual void PostRender() __asm__("fn_7F038E9C");
    virtual TBOOL Create(TINT a_eBlendMode);
    virtual void SetBlendMode(TINT a_eBlendMode, TINT a_iUnk);
    virtual void Unk7F037CEC(TINT a_iUnk, TINT a_iIndex) __asm__("fn_7F039AA8");

    void SetOrderTable(TOrderTable *a_pOrderTable, TINT a_iUnk);
    void Unk7F0384AC() __asm__("fn_7F0384AC");

    TFLOAT m_aUnk54[4];
    TFLOAT m_aUnk64[4];
    TUINT8 m_aUnk74;
    TUINT8 m_aUnk75[4];
    TUINT8 m_aUnk79[3];
    TOrderTable *m_pOrderTable;
    TINT m_aiUnk80[4];
};

class ASkinMeshHAL : public ASkinMesh {
    TDECLARE_CLASS();

public:
    ASkinMeshHAL();
    virtual TBOOL Render() __asm__("fn_7F038EE4");
    virtual void OnDestroy();

    TBOOL Unk7F0397D0(void *a_pData);

    TUnkMeshData *m_pUnk18;
    TUINT32 m_iUnk1C;
};

TClass *ASkinShaderHAL::GetClass() const { return &ms_oClass; }
TObject *ASkinShaderHAL::CreateTObject() { return (TObject *)new ASkinShaderHAL(); }
TObject *ASkinShaderHAL::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ASkinShaderHAL(); }
void ASkinShaderHAL::InitialiseClass() {}
void ASkinShaderHAL::DeinitialiseClass() {}
TClass ASkinShaderHAL::ms_oClass("ASkinShaderHAL", &ASkinShader::ms_oClass, ASkinShaderHAL::CreateTObject, ASkinShaderHAL::CreateTObjectInPlace,
                       ASkinShaderHAL::InitialiseClass, ASkinShaderHAL::DeinitialiseClass, 0x10000,
                       sizeof(ASkinShaderHAL), 4);

TClass *ASkinMaterialHAL::GetClass() const { return &ms_oClass; }
TObject *ASkinMaterialHAL::CreateTObject() { return (TObject *)new ASkinMaterialHAL(); }
TObject *ASkinMaterialHAL::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ASkinMaterialHAL(); }
void ASkinMaterialHAL::InitialiseClass() {}
void ASkinMaterialHAL::DeinitialiseClass() {}
TClass ASkinMaterialHAL::ms_oClass("ASkinMaterialHAL", &ASkinMaterial::ms_oClass, ASkinMaterialHAL::CreateTObject, ASkinMaterialHAL::CreateTObjectInPlace,
                       ASkinMaterialHAL::InitialiseClass, ASkinMaterialHAL::DeinitialiseClass, 0x10000,
                       sizeof(ASkinMaterialHAL), 4);

TClass *ASkinMeshHAL::GetClass() const { return &ms_oClass; }
TObject *ASkinMeshHAL::CreateTObject() { return (TObject *)new ASkinMeshHAL(); }
TObject *ASkinMeshHAL::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ASkinMeshHAL(); }
void ASkinMeshHAL::InitialiseClass() {}
void ASkinMeshHAL::DeinitialiseClass() {}
TClass ASkinMeshHAL::ms_oClass("ASkinMeshHAL", &ASkinMesh::ms_oClass, ASkinMeshHAL::CreateTObject, ASkinMeshHAL::CreateTObjectInPlace,
                       ASkinMeshHAL::InitialiseClass, ASkinMeshHAL::DeinitialiseClass, 0x10000,
                       sizeof(ASkinMeshHAL), 4);

ASkinShaderHAL::ASkinShaderHAL()
{
}

ASkinMesh *ASkinShaderHAL::CreateMesh(const TCHAR *a_szName)
{
    ASkinMeshHAL *pMesh = new ASkinMeshHAL();
    pMesh->m_pOwnerShader = this;
    return pMesh;
}

ASkinMaterial *ASkinShaderHAL::CreateMaterial(const TCHAR *a_szName)
{
    ASkinMaterialHAL *pMaterial = new ASkinMaterialHAL();
    pMaterial->m_pShader = this;
    return pMaterial;
}

TBOOL ASkinMaterialHAL::Create(TINT a_eBlendMode)
{
    SetBlendMode(a_eBlendMode, 0);
    return ASkinMaterial::Create(a_eBlendMode);
}

void ASkinMaterialHAL::OnDestroy()
{
    SetOrderTable(TNULL, 0);
    TMaterial::OnDestroy();
}

void ASkinMaterialHAL::SetOrderTable(TOrderTable *a_pOrderTable, TINT a_iUnk)
{
    TOrderTable *pOld = m_pOrderTable;
    if (a_pOrderTable != pOld) {
        if (pOld != TNULL)
            pOld->DeregisterMaterial(m_pRegMaterial);
        if (a_pOrderTable != TNULL)
            a_pOrderTable->RegisterMaterial(this);
        m_pOrderTable = a_pOrderTable;
    }
}

ASkinMeshHAL::ASkinMeshHAL()
    : m_pUnk18(TNULL)
{
}

void ASkinMeshHAL::OnDestroy()
{
    ASkinMesh::OnDestroy();
}

ASkinShaderHAL::~ASkinShaderHAL()
{
}

TBOOL ASkinShaderHAL::Create()
{
    m_oTable0.Create(this, -390);
    m_aTables[0].Create(this, 1000);
    m_aTables[1].Create(this, 4100);
    m_aTables[2].Create(this, 5100);
    m_oTable4.Create(this, -400);
    m_iUnk88 = 0;
    Validate();
    TShader::Create();
    m_pUnk8C = CreateMaterial("no_mat");
    m_pUnk8C->Create(0);
    return TTRUE;
}

void ASkinShaderHAL::StartFlush()
{
    fn_8003E6C0(1);
    fn_8003E880(1, 0);
    fn_8003E6C0(1);
    fn_8003E6EC(1);
    fn_8003E718(1, 3, 1);
    fn_8003E66C(1, 4, 5, 0xF);
    GXColor oColour = { 0xFF, 0xFF, 0xFF, 0xFF };
    fn_8003C848(4, oColour);
}

void ASkinShaderHAL::EndFlush()
{
    fn_8003E30C(1);
    fn_8003B04C(1);
    fn_8003E30C(1);
    fn_8003E718(1, 3, 1);
    fn_8003E66C(1, 4, 5, 0xF);
    fn_8003E0A0(6, 0xA, 1, 0, 0);
    fn_8003E6C0(1);
    fn_8003E6EC(1);
}

TOrderTable *ASkinShaderHAL::GetOrderTable(TINT a_iIndex)
{
    return &m_aTables[a_iIndex];
}

ASkinMaterialHAL::ASkinMaterialHAL()
    : m_pOrderTable(TNULL)
{
    for (TINT i = 0; i < 4; i++) {
        m_aUnk75[i] = 0;
        m_aUnk54[i] = 0.0f;
        m_aUnk64[i] = 0.0f;
        m_aiUnk80[i] = 1;
    }
    m_aiUnk80[0] = 0;
}

void ASkinMaterialHAL::SetBlendMode(TINT a_eBlendMode, TINT a_iUnk)
{
    if (a_iUnk == 0) {
        switch (a_eBlendMode) {
        case 0:
            SetOrderTable(&static_cast<ASkinShaderHAL *>(ASkinShader::ms_pSingleton)->m_oTable0, 0);
            break;
        case 1:
            Unk7F0384AC();
            break;
        case 3:
            Unk7F0384AC();
            break;
        case 2:
            Unk7F0384AC();
            break;
        case 4:
            Unk7F0384AC();
            break;
        case 5:
            Unk7F0384AC();
            break;
        case 6:
            Unk7F0384AC();
            break;
        case 7:
            SetOrderTable(&static_cast<ASkinShaderHAL *>(ASkinShader::ms_pSingleton)->m_oTable4, 0);
            break;
        default:
            break;
        }
    }
    ASkinMaterial::SetBlendMode(a_eBlendMode, 0);
}


TBOOL ASkinMeshHAL::Unk7F0397D0(void *a_pData)
{
    Validate();
    m_pUnk18 = (TUnkMeshData *)a_pData;
    for (TINT i = 0; i < m_pUnk18->m_iCount; i++) {
        TUnkMeshEntry *pEntry = &m_pUnk18->m_pEntries[i];
        fn_80013F34(pEntry->m_uiUnk00, pEntry->m_uiUnk04);
    }
    m_State |= 1;
    return TTRUE;
}
