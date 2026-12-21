// Stub written by tools/gen_class_stubs.py: only the registration of
// classes TShader, TMaterial and TMesh: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"
#include "toshi/TStringManager.h"
#include "toshi/TUtil.h"
#include "toshi/TRenderInterface.h"

class TShader : public TObject {
    TDECLARE_CLASS();

public:
    enum {
        State_Created = 1,
        State_Validated = 2,
    };

    class TShaderList {
    public:
        TShaderList();
        void AddShader(TShader *a_pShader);
        void RemoveShader(TShader *a_pShader);

        TShader *m_pRoot;
    };

    TShader();
    virtual ~TShader();

    virtual void OnDestroy();
    virtual void Flush();
    virtual void StartFlush() = 0;
    virtual void EndFlush() = 0;
    virtual TBOOL Create();
    virtual TBOOL Validate();
    virtual void Invalidate();
    virtual const TCHAR *GetShaderPrefix() = 0;
    virtual void Render(void *a_pRenderPacket) = 0;

    static TShaderList sm_oShaderList __asm__("lbl_80136394");

    TUINT32 m_State;
    TShader *m_pNextShader;
};

class TMaterial : public TObject {
    TDECLARE_CLASS();

public:
    enum {
        FLAGS_CREATED = 0x10,
    };

    TMaterial();
    virtual ~TMaterial();
    virtual void OnDestroy();
    virtual TBOOL Create();
    virtual void PreRender() {}
    virtual void PostRender() {}

    void SetName(const TCHAR *a_szName);
    void SetFlags(TUINT32 a_eFlags, TBOOL a_bEnable);

    TUINT32 m_Flags;
    TShader *m_pShader;
    void *m_pRegMaterial;
    TUINT32 m_iNumTex;
    void *m_pTextures[6];
    TCHAR m_szName[0x20];
};

class TMesh : public TObject {
    TDECLARE_CLASS();

public:
    enum {
        State_Created = 1,
        State_Validated = 2,
    };

    TMesh();

    virtual TBOOL Validate()
    {
        m_State |= State_Validated;
        return TTRUE;
    }
    virtual void Invalidate() { m_State &= ~State_Validated; }
    virtual TBOOL Create()
    {
        m_State |= State_Created;
        return TTRUE;
    }
    virtual TBOOL Render() { return TTRUE; }
    virtual void OnDestroy() { m_State &= ~State_Created; }

    virtual ~TMesh() {}

    void DestroyResource();

    void *m_pMaterial;
    void *m_pOwnerShader;
    TUINT32 m_State;
};

TDEFINE_CLASS_NORUNTIME(TShader, TObject, 0x10000, 1);

TDEFINE_CLASS_NORUNTIME(TMaterial, TObject, 0x10000, 1);

TMaterial::~TMaterial() {}

TDEFINE_CLASS_NORUNTIME(TMesh, TObject, 0x10000, 1);

TShader::TShaderList TShader::sm_oShaderList;

TShader::TShaderList::TShaderList()
{
    m_pRoot = TNULL;
}

void TShader::TShaderList::AddShader(TShader *a_pShader)
{
    TShader *pLastShader = TNULL;
    TShader *pShader = m_pRoot;
    while (pShader) {
        pLastShader = pShader;
        pShader = pShader->m_pNextShader;
    }

    if (pLastShader == TNULL)
        m_pRoot = a_pShader;
    else
        pLastShader->m_pNextShader = a_pShader;

    a_pShader->m_pNextShader = TNULL;
}

void TShader::TShaderList::RemoveShader(TShader *a_pShader)
{
    TShader *pCurrShader = m_pRoot;
    TShader *pPrevShader = TNULL;

    while (pCurrShader) {
        if (pCurrShader == a_pShader) {
            if (pPrevShader)
                pPrevShader->m_pNextShader = pCurrShader->m_pNextShader;
            else
                m_pRoot = m_pRoot->m_pNextShader;
            pCurrShader->m_pNextShader = TNULL;
            break;
        }
        pPrevShader = pCurrShader;
        pCurrShader = pCurrShader->m_pNextShader;
    }
}

TShader::TShader()
{
    m_State = 0;
    sm_oShaderList.AddShader(this);
}

TShader::~TShader()
{
    sm_oShaderList.RemoveShader(this);
}

void TShader::Flush()
{
}

TBOOL TShader::Create()
{
    m_State |= State_Created;
    return TTRUE;
}

void TShader::OnDestroy()
{
    m_State &= ~State_Created;
}

TBOOL TShader::Validate()
{
    m_State |= State_Validated;
    return TTRUE;
}

void TShader::Invalidate()
{
    m_State &= ~State_Validated;
}

TMaterial::TMaterial()
{
    m_Flags = 0;
    m_pShader = TNULL;
    m_iNumTex = 0;
    for (TUINT i = 0; i < 6; i++)
        m_pTextures[i] = TNULL;
    m_pRegMaterial = TNULL;
    m_szName[0] = '\0';
}

TBOOL TMaterial::Create()
{
    m_Flags |= FLAGS_CREATED;
    return TTRUE;
}

void TMaterial::OnDestroy()
{
    m_Flags &= ~FLAGS_CREATED;
}

void TMaterial::SetName(const TCHAR *a_szName)
{
    if (a_szName == TNULL)
        m_szName[0] = '\0';
    TINT iNameLen = TStringManager::String8Length(a_szName);
    if (iNameLen > 0x1E)
        TUtil::Log("[ERROR] %s is to long, needs to be less then %d characters\n", a_szName, 0x1F);
    TStringManager::String8Copy(m_szName, a_szName, 0x1F);
}

void TMaterial::SetFlags(TUINT32 a_eFlags, TBOOL a_bEnable)
{
    if (a_bEnable)
        m_Flags |= a_eFlags;
    else
        m_Flags &= ~a_eFlags;
}

void TMesh::DestroyResource()
{
    Invalidate();
    OnDestroy();
    delete this;
    TRenderInterface::GetSingleton()->FlushDyingResources();
}
