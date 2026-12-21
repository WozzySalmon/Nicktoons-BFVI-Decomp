// Stub written by tools/gen_class_stubs.py: only the registration of
// classes ASysShaderHAL, ASysMaterialHAL and ASysMeshHAL: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class TOrderTable {
public:
    TUINT8 m_aUnk[0x14];
};

class TShader {
public:
    static TClass ms_oClass;
};

class ASysShader {
public:
    static TClass ms_oClass;
};

class TMaterial : public TObject {
public:
    virtual ~TMaterial();
    virtual void OnDestroy() __asm__("OnDestroy__9TMaterial");
    virtual TBOOL Create() __asm__("Create__9TMaterial");
    virtual void PreRender() __asm__("PreRender__9TMaterial");
    virtual void PostRender() __asm__("PostRender__9TMaterial");
};

class ASysMaterial : public TMaterial {
public:
    ASysMaterial() __asm__("fn_7F03381C");
    virtual TBOOL Create() __asm__("fn_7F033F8C");
    virtual TBOOL Create(TINT a_eBlendMode) __asm__("fn_7F033F6C");
    virtual void SetBlendMode(TINT a_eBlendMode) __asm__("fn_7F0338AC");
    static TClass ms_oClass;

    TUINT8 m_aUnk[0x6c];
};

class TMesh : public TObject {
public:
    virtual ~TMesh();
    virtual TBOOL Validate() __asm__("Validate__5TMesh");
    virtual void Invalidate() __asm__("Invalidate__5TMesh");
    virtual TBOOL Create() __asm__("Create__5TMesh");
    virtual TBOOL Render() __asm__("Render__5TMesh");
    virtual void OnDestroy() __asm__("OnDestroy__5TMesh");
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
};

class ASysShaderHAL : public TObject {
    TDECLARE_CLASS();

public:
    ASysShaderHAL() __asm__("fn_7F034154");

    void OnDestroy();
    void Flush();
    TBOOL Validate();
    void Invalidate();

    TUINT32 m_State; // 0x4
    TUINT8 m_aUnk8[8]; // 0x8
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
    virtual void PreRender() __asm__("fn_7F0348D8");
    virtual void PostRender();
    virtual TBOOL Create(TINT a_eBlendMode);
    virtual void SetBlendMode(TINT a_eBlendMode) __asm__("fn_7F0347D0");

    TINT *m_pAssignedOrderTable; // 0x70
    TUINT8 m_aUnk74[0xc]; // 0x74
};

class ASysMeshHAL : public ASysMesh {
    TDECLARE_CLASS();

public:
    ASysMeshHAL() __asm__("fn_7F034A64");
    virtual ~ASysMeshHAL();
    virtual TBOOL Render() __asm__("fn_7F034AD0");
    virtual void Unlock(TUINT16 a_uiNumVertices, TUINT16 a_uiNumIndices);
    virtual void SetZBias(TINT a_iZBias);

    TUINT8 m_aUnk[0x44];
};

void fn_7F1804EC(ASysShaderHAL *a_pThis) __asm__("OnDestroy__7TShader");
TBOOL fn_7F1804FC(ASysShaderHAL *a_pThis) __asm__("Validate__7TShader");
void fn_7F180514(ASysShaderHAL *a_pThis) __asm__("Invalidate__7TShader");
void fn_7F17F1D0(void *a_pObj) __asm__("fn_7F17F1D0");
void fn_7F183D6C(TOrderTable *a_pTable) __asm__("fn_7F183D6C");
void fn_8003E74C(TINT a_iValue) __asm__("fn_8003E74C");
extern void *lbl_80136944 __asm__("lbl_80136944");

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

ASysMeshHAL::~ASysMeshHAL() {}

void ASysShaderHAL::OnDestroy()
{
    fn_7F1804EC(this);
}

void ASysShaderHAL::Flush()
{
    fn_7F17F1D0(lbl_80136944);
    fn_7F183D6C(&m_oOrderTable0);
    fn_7F183D6C(&m_oOrderTable1);
    fn_8003E74C(1);
}

TBOOL ASysShaderHAL::Validate()
{
    return fn_7F1804FC(this);
}

void ASysShaderHAL::Invalidate()
{
    if (m_State & 2) {
        fn_7F180514(this);
    }
}

ASysMaterialHAL::ASysMaterialHAL()
    : m_pAssignedOrderTable(TNULL)
{
}

void ASysMaterialHAL::PostRender()
{
}

TBOOL ASysMaterialHAL::Create(TINT a_eBlendMode)
{
    SetBlendMode(a_eBlendMode);
    return TMaterial::Create();
}

ASysMeshHAL::ASysMeshHAL()
{
}

void ASysMeshHAL::Unlock(TUINT16 a_uiNumVertices, TUINT16 a_uiNumIndices)
{
    ASysMesh::Unlock(a_uiNumVertices, a_uiNumIndices);
}

void ASysMeshHAL::SetZBias(TINT a_iZBias)
{
}
