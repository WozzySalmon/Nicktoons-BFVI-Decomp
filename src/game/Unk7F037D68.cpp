// Stub written by tools/gen_class_stubs.py: only the registration of
// classes ASkinShaderHAL, ASkinMaterialHAL and ASkinMeshHAL: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"
#include "toshi/TSingleton.h"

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
    TOrderTable() __asm__("fn_7F183824");
    TBOOL Create(TShader *a_pShader, TINT a_iPriority) __asm__("fn_7F183AA4");
    TRegMaterial *RegisterMaterial(TMaterial *a_pMaterial) __asm__("fn_7F183AE8");
    void DeregisterMaterial(TRegMaterial *a_pRegMaterial) __asm__("fn_7F183BC4");

    TUINT8 m_aUnk[0x14];
};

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
    virtual void StartFlush() __asm__("fn_7F038140");
    virtual void EndFlush() __asm__("fn_7F0381D4");
    virtual TBOOL Create() __asm__("fn_7F037FB0");
    virtual void Render(void *a_pRenderPacket) __asm__("fn_7F039050");
    virtual ASkinMaterial *CreateMaterial(const TCHAR *a_szName);
    virtual ASkinMesh *CreateMesh(const TCHAR *a_szName);
    virtual TINT AddLight(const TVector3 &a_rPosition, TFLOAT a_fIntensity) __asm__("fn_7F039A68");
    virtual void SetLight(TINT a_iIndex, const TVector3 &a_rPosition, TFLOAT a_fIntensity) __asm__("fn_7F039A70");
    virtual void RemoveLight(TINT a_iIndex) __asm__("fn_7F039A74");
    virtual void Unk30() __asm__("fn_7F039A78");
    virtual TFLOAT Unk31() __asm__("fn_7F039A7C");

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
    ASkinMaterialHAL() __asm__("fn_7F038254");
    virtual void OnDestroy();
    virtual void PreRender() __asm__("fn_7F038550");
    virtual void PostRender() __asm__("fn_7F038E9C");
    virtual TBOOL Create(TINT a_eBlendMode);
    virtual void SetBlendMode(TINT a_eBlendMode, TINT a_iUnk) __asm__("fn_7F0383EC");
    virtual void Unk7F037CEC(TINT a_iUnk, TINT a_iIndex) __asm__("fn_7F039AA8");

    void SetOrderTable(TOrderTable *a_pOrderTable, TINT a_iUnk);

    TFLOAT m_aUnk54[4];
    TFLOAT m_aUnk64[4];
    TUINT8 m_aUnk74;
    TUINT8 m_aUnk75[4];
    TUINT8 m_aUnk79[3];
    TOrderTable *m_pOrderTable;
    TINT m_iUnk80;
    TINT m_aiUnk84[3];
};

class ASkinMeshHAL : public ASkinMesh {
    TDECLARE_CLASS();

public:
    ASkinMeshHAL();
    virtual TBOOL Render() __asm__("fn_7F038EE4");
    virtual void OnDestroy();

    void *m_pUnk18;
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


