// Stub written by tools/gen_class_stubs.py: only the registration of
// classes ALineShaderHAL, ALineMaterialHAL and ALineMeshHAL: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"
#include "toshi/TSingleton.h"

class TVector3;
class TRegMaterial;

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
    virtual void *Unk10() __asm__("fn_7F037218");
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

    TUINT32 m_eFlags;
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

class ALineShader : public TShader, public TSingleton<ALineShader> {
public:
    virtual ~ALineShader();
    virtual TBOOL Create() __asm__("fn_7F036FB4");
    virtual TMaterial *CreateMaterial(const TCHAR *a_szName) = 0;
    virtual TMesh *CreateMesh(const TCHAR *a_szName) = 0;
    virtual void FlushLines() __asm__("fn_7F037210");
    virtual void AddLines(const TVector3 *a_pStarts, const TVector3 *a_pEnds, const TUINT32 *a_pStartColours,
                          const TUINT32 *a_pEndColours, TINT a_iNumLines) = 0;
    virtual void AddLineDirect(const TVector3 &a_rcStart, const TVector3 &a_rcEnd, TUINT32 a_uiStartColour,
                               TUINT32 a_uiEndColour) = 0;
    virtual void AddTriangle(const TVector3 *a_pVertices, TUINT32 a_uiColour) = 0;
    virtual void Unk18() __asm__("fn_7F037214");

    ALineShader() __asm__("fn_7F036F40");

    static TClass ms_oClass;
};

class ALineMaterial : public TMaterial {
public:
    virtual ~ALineMaterial();
    ALineMaterial() __asm__("fn_7F036FD4");

    static TClass ms_oClass;
};

class ALineMesh : public TMesh {
public:
    virtual ~ALineMesh();
    virtual TBOOL Render() __asm__("fn_7F037224");

    ALineMesh() __asm__("fn_7F037040");

    static TClass ms_oClass;
};

class ALineShaderHAL : public ALineShader {
    TDECLARE_CLASS();

public:
    virtual ~ALineShaderHAL() {};

    ALineShaderHAL() __asm__("fn_7F037444");

    virtual void StartFlush();
    virtual void EndFlush();
    virtual void AddTriangle(const TVector3 *a_pVertices, TUINT32 a_uiColour);
    virtual void AddLines(const TVector3 *a_pStarts, const TVector3 *a_pEnds, const TUINT32 *a_pStartColours,
                          const TUINT32 *a_pEndColours, TINT a_iNumLines);

    virtual void OnDestroy();
    virtual TBOOL Create();
    virtual void Render(void *a_pRenderPacket);
    virtual TMaterial *CreateMaterial(const TCHAR *a_szName);
    virtual TMesh *CreateMesh(const TCHAR *a_szName);
    virtual void AddLineDirect(const TVector3 &a_rcStart, const TVector3 &a_rcEnd, TUINT32 a_uiStartColour,
                               TUINT32 a_uiEndColour);
};

inline void ALineShaderHAL::StartFlush() {}
inline void ALineShaderHAL::EndFlush() {}
inline void ALineShaderHAL::AddTriangle(const TVector3 *a_pVertices, TUINT32 a_uiColour) {}
inline void ALineShaderHAL::AddLines(const TVector3 *a_pStarts, const TVector3 *a_pEnds, const TUINT32 *a_pStartColours,
                                     const TUINT32 *a_pEndColours, TINT a_iNumLines) {}

class ALineMaterialHAL : public ALineMaterial {
    TDECLARE_CLASS();
};

class ALineMeshHAL : public ALineMesh {
    TDECLARE_CLASS();
};

TClass *ALineShaderHAL::GetClass() const { return &ms_oClass; }
TObject *ALineShaderHAL::CreateTObject() { return (TObject *)new ALineShaderHAL(); }
TObject *ALineShaderHAL::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ALineShaderHAL(); }
void ALineShaderHAL::InitialiseClass() {}
void ALineShaderHAL::DeinitialiseClass() {}
TClass ALineShaderHAL::ms_oClass("ALineShaderHAL", &ALineShader::ms_oClass, ALineShaderHAL::CreateTObject, ALineShaderHAL::CreateTObjectInPlace,
                       ALineShaderHAL::InitialiseClass, ALineShaderHAL::DeinitialiseClass, 0x10000,
                       sizeof(ALineShaderHAL), 4);

TDEFINE_CLASS_EXTERN(ALineMaterialHAL, ALineMaterial, 0x10000, 4);

TDEFINE_CLASS_EXTERN(ALineMeshHAL, ALineMesh, 0x10000, 4);

void ALineShaderHAL::OnDestroy()
{
    TShader::OnDestroy();
}

TMaterial *ALineShaderHAL::CreateMaterial(const TCHAR *a_szName)
{
    return TNULL;
}

void ALineShaderHAL::Render(void *a_pRenderPacket)
{
}

TMesh *ALineShaderHAL::CreateMesh(const TCHAR *a_szName)
{
    return TNULL;
}
