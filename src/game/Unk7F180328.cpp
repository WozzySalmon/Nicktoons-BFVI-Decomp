// Stub written by tools/gen_class_stubs.py: only the registration of
// classes TShader, TMaterial and TMesh: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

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
    virtual void Render(void *a_pRenderPacket) = 0;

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

    void *m_pMaterial;
    void *m_pOwnerShader;
    TUINT32 m_State;
};

TDEFINE_CLASS_NORUNTIME(TShader, TObject, 0x10000, 1);

TDEFINE_CLASS_NORUNTIME(TMaterial, TObject, 0x10000, 1);

TMaterial::~TMaterial() {}

TDEFINE_CLASS_NORUNTIME(TMesh, TObject, 0x10000, 1);

TShader::TShaderList::TShaderList()
{
    m_pRoot = TNULL;
}

void TShader::Flush()
{
}

void TShader::OnDestroy()
{
    m_State &= ~State_Created;
}

void TShader::Invalidate()
{
    m_State &= ~State_Validated;
}

void TMaterial::OnDestroy()
{
    m_Flags &= ~FLAGS_CREATED;
}
