// Stub written by tools/gen_class_stubs.py: only the registration of
// classes ASkinShaderHAL, ASkinMaterialHAL and ASkinMeshHAL: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"
#include "toshi/TSingleton.h"
#include "toshi/TMatrix44.h"
#include "toshi/TVector4.h"
#include "toshi/TVector3.h"

class TShader;
class TMaterial;
class TRegMaterial;
class TOrderTable;
class TVector3;
class ASkinMaterial;
class ASkinMesh;

class TShader : public TObject {
public:
    virtual ~TShader();
    virtual void OnDestroy() __asm__("OnDestroy__7TShader");
    virtual void Flush() __asm__("Flush__7TShader");
    virtual void StartFlush() = 0;
    virtual void EndFlush() = 0;
    virtual TBOOL Create() __asm__("Create__7TShader");
    virtual TBOOL Validate() __asm__("Validate__7TShader");
    virtual void Invalidate() __asm__("Invalidate__7TShader");
    virtual const TCHAR *GetShaderPrefix() = 0;
    virtual void Render(void *a_pRenderPacket) = 0;

    TUINT32 m_State;
    TShader *m_pNextShader;
};

class TMaterial : public TObject {
public:
    virtual ~TMaterial();
    virtual void OnDestroy() __asm__("OnDestroy__9TMaterial");
    virtual TBOOL Create() __asm__("Create__9TMaterial");
    virtual void PreRender() __asm__("PreRender__9TMaterial");
    virtual void PostRender() __asm__("PostRender__9TMaterial");

    TUINT32 m_Flags;
    TShader *m_pShader;
    TRegMaterial *m_pRegMaterial;
    TUINT32 m_iNumTextures;
    void *m_pTextures[6];
    TCHAR m_szName[0x20];
};

class TMesh : public TObject {
public:
    virtual ~TMesh();
    virtual TBOOL Validate() __asm__("Validate__5TMesh");
    virtual void Invalidate() __asm__("Invalidate__5TMesh");
    virtual TBOOL Create() __asm__("Create__5TMesh");
    virtual TBOOL Render() __asm__("Render__5TMesh");
    virtual void OnDestroy() __asm__("OnDestroy__5TMesh");

    TMaterial *m_pMaterial;
    TShader *m_pOwnerShader;
    TUINT32 m_State;
};

class TOrderTable {
public:
    TOrderTable() __asm__("__11TOrderTable");
    ~TOrderTable();
    TBOOL Create(TShader *a_pShader, TINT a_iPriority) __asm__("Create__11TOrderTableP7TShaderi");
    TRegMaterial *RegisterMaterial(TMaterial *a_pMaterial) __asm__("RegisterMaterial__11TOrderTableP9TMaterial");
    void DeregisterMaterial(TRegMaterial *a_pRegMaterial) __asm__("DeregisterMaterial__11TOrderTableP12TRegMaterial");

    TUINT8 m_aUnk[0x14];
};

struct GXColor {
    TUINT8 r, g, b, a;
};

class TRenderPacket;

class TRegMaterial {
public:
    TRenderPacket *AddRenderPacket(TMesh *a_pMesh) __asm__("AddRenderPacket__12TRegMaterialP5TMesh");
};

class TRenderContext {
public:
    TUINT8 m_aUnk00[0x48];
    void *m_pUnk48;
    TUINT8 m_aUnk4C[4];
    TMatrix44 m_oModelViewMatrix;
    TMatrix44 m_oWorldViewMatrix;
    TUINT8 m_aUnkB0[0xA0];
    TVector4 m_oAmbientColor;
    TUINT8 m_aUnk160[0x250];
    TFLOAT m_fUnk3B0;
    TUINT8 m_aUnk3B4[4];
    TFLOAT m_fUnk3B8;
};

class TRenderPacket {
public:
    void SetModelViewMatrix(const TMatrix44 &a_rMatrix) __asm__("SetModelViewMatrix__13TRenderPacketRC9TMatrix44");

    TUINT8 m_aUnk00[0x50];
    TUINT32 m_uiUnk50;
    TUINT8 m_aUnk54[4];
    TVector3 m_oUnk58;
    TVector3 m_oUnk64;
    TVector3 m_oUnk70;
    TUINT8 m_auiUnk7C;
    TUINT8 m_auiUnk7D;
};

class TRenderInterface {
public:
    TRenderContext *GetCurrentContext() __asm__("fn_7F17F1D0");

    TUINT8 m_aUnk00[0xA0];
    TMatrix44 m_oLightDirection;
    TMatrix44 m_oLightColour;

    static TRenderInterface *ms_pSingleton __asm__("lbl_80136944");
    static TRenderInterface *GetSingleton() { return ms_pSingleton; }
};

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

class ASkinShader : public TShader, public TSingleton<ASkinShader> {
public:
    ASkinShader() __asm__("fn_7F0378E0");
    virtual ~ASkinShader();
    virtual const TCHAR *GetShaderPrefix() __asm__("fn_7F037C94");
    virtual void EnableRenderEnvMap(TBOOL a_bEnable) __asm__("EnableRenderEnvMap__11ASkinShaderi");
    virtual TBOOL IsHighEndSkinning() __asm__("IsHighEndSkinning__11ASkinShader");
    virtual void EnableHighEndSkinning(TBOOL a_bEnable) __asm__("EnableHighEndSkinning__11ASkinShaderi");
    virtual TBOOL IsCapableHighEndSkinning() __asm__("IsCapableHighEndSkinning__11ASkinShader");
    virtual TBOOL IsLightScattering() __asm__("IsLightScattering__11ASkinShader");
    virtual void SetLightScattering(TBOOL a_bEnable) __asm__("SetLightScattering__11ASkinShaderi");
    virtual TBOOL IsAlphaBlendMaterial() __asm__("IsAlphaBlendMaterial__11ASkinShader");
    virtual void SetAlphaBlendMaterial(TBOOL a_bIsAlphaBlendMaterial) __asm__("SetAlphaBlendMaterial__11ASkinShaderi");
    virtual ASkinMaterial *CreateMaterial(const TCHAR *a_szName) = 0;
    virtual ASkinMesh *CreateMesh(const TCHAR *a_szName) = 0;
    virtual TINT AddLight(const TVector3 &a_rPosition, TFLOAT a_fIntensity) = 0;
    virtual void SetLight(TINT a_iIndex, const TVector3 &a_rPosition, TFLOAT a_fIntensity) = 0;
    virtual void RemoveLight(TINT a_iIndex) = 0;
    virtual void EnableClouds(TBOOL a_bEnabled) __asm__("EnableClouds__11ASkinShaderi");
    virtual TBOOL IsEnabledClouds() __asm__("IsEnabledClouds__11ASkinShader");
    virtual TBOOL IsCapablePointLights() __asm__("IsCapablePointLights__11ASkinShader");
    virtual void SetPointLights(TBOOL a_bEnabled) __asm__("SetPointLights__11ASkinShaderi");
    virtual TBOOL IsPointLightsEnabled() __asm__("IsPointLightsEnabled__11ASkinShader");

    TINT32 m_iSomeColour;
    TINT m_iUnk14;
    TFLOAT m_fUnk18;
    TINT m_iUnk1C;

    static TClass ms_oClass;
};

class ASkinMaterial : public TMaterial {
public:
    ASkinMaterial() __asm__("fn_7F037974");
    virtual ~ASkinMaterial();
    virtual TBOOL Create() __asm__("fn_7F037CF0");
    virtual TBOOL Create(TINT a_eBlendMode)
    {
        SetBlendMode(a_eBlendMode, 0);
        return TMaterial::Create();
    }
    virtual void SetBlendMode(TINT a_eBlendMode, TINT a_iUnk) __asm__("fn_7F0379F0");
    virtual void Unk7F037CEC(TINT a_iUnk, TINT a_iIndex) __asm__("fn_7F037CEC");

    TINT m_eBlendMode;
    TINT m_iUnk50;

    static TClass ms_oClass;
};

class ASkinMesh : public TMesh {
public:
    ASkinMesh() __asm__("fn_7F037A1C");
    virtual ~ASkinMesh();
    virtual void OnDestroy() __asm__("fn_7F037AA0");

    TUINT32 m_uiUnk10;
    TMaterial *m_pUnk14;

    static TClass ms_oClass;
};

class ASkinShaderHAL : public ASkinShader {
    TDECLARE_CLASS();

public:
    ASkinShaderHAL();
    virtual ~ASkinShaderHAL();
    virtual void OnDestroy() __asm__("fn_7F038094");
    virtual void Flush() __asm__("fn_7F03813C");
    virtual void StartFlush();
    virtual void EndFlush();
    virtual TBOOL Create();
    virtual void Render(void *a_pRenderPacket) __asm__("fn_7F039050");
    virtual ASkinMaterial *CreateMaterial(const TCHAR *a_szName);
    virtual ASkinMesh *CreateMesh(const TCHAR *a_szName);
    virtual TINT AddLight(const TVector3 &a_rPosition, TFLOAT a_fIntensity) __asm__("fn_7F039A68");
    virtual void SetLight(TINT a_iIndex, const TVector3 &a_rPosition, TFLOAT a_fIntensity) __asm__("fn_7F039A70");
    virtual void RemoveLight(TINT a_iIndex) __asm__("fn_7F039A74");
    virtual void Unk30() __asm__("fn_7F039A78");
    virtual TFLOAT Unk31() __asm__("fn_7F039A7C");

    TOrderTable *GetOrderTable(TINT a_iIndex) __asm__("GetOrderTable__14ASkinShaderHALi");

    TINT m_iUnk20;
    TOrderTable m_oTable0;
    TOrderTable m_aTables[3];
    TOrderTable m_oTable4;
    TINT m_iUnk88;
    ASkinMaterial *m_pUnk8C;
    TINT m_iUnk90;
};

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
