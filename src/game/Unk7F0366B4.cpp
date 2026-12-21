// Stub written by tools/gen_class_stubs.py: only the registration of
// classes ASpriteShaderHAL, ASpriteMaterialHAL and ASpriteMeshHAL: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class ASpriteShader : public TObject {
public:
    virtual ~ASpriteShader();
    static TClass ms_oClass;
};

class ASpriteMaterial : public TObject {
public:
    virtual ~ASpriteMaterial();
    static TClass ms_oClass;
};

class ASpriteMesh {
public:
    static TClass ms_oClass;
};

class ASpriteShaderHAL : public ASpriteShader {
    TDECLARE_CLASS();

public:
    virtual ~ASpriteShaderHAL();

    ASpriteShaderHAL() __asm__("fn_7F036804");

    virtual void Unk7F036B5C(TINT a_iUnk);
    virtual void Unk7F036B60(TINT a_iUnk);
    virtual void Unk7F036B64(TINT a_iUnk);
    virtual void Unk7F036B68(TINT a_iUnk);
    virtual void Unk7F036B6C(TINT a_iUnk);
    virtual void Unk7F036B70(TINT a_iUnk, TINT a_iUnk2);
    virtual void Unk7F036B74(TINT a_iUnk, TINT a_iUnk2);
    virtual void Unk7F036B78(TINT a_iUnk);
    virtual void Unk7F036B7C(TINT a_iUnk);
    virtual void Unk7F036BA0();
    virtual void Render(void *a_pRenderPacket);
    virtual void Flush();
    virtual void StartFlush();
    virtual void EndFlush();
    virtual void Unk7F036BA4(TINT a_iUnk);
    virtual void Unk7F036BA8();
    virtual void Unk7F036BAC();

    TUINT8 m_aUnk[0xfc];
};

class ASpriteMaterialHAL : public ASpriteMaterial {
    TDECLARE_CLASS();

public:
    virtual ~ASpriteMaterialHAL();

    ASpriteMaterialHAL() __asm__("fn_7F036BF8");

    virtual void PreRender();
    virtual void PostRender();

    TUINT8 m_aUnk[0x54];
};

class ASpriteMeshHAL {
    TDECLARE_CLASS();

public:
    ASpriteMeshHAL() __asm__("fn_7F036C88");

    virtual TBOOL Render();

    TUINT8 m_aUnk[0x1c];
};

TClass *ASpriteShaderHAL::GetClass() const { return &ms_oClass; }
TObject *ASpriteShaderHAL::CreateTObject() { return (TObject *)new ASpriteShaderHAL(); }
TObject *ASpriteShaderHAL::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ASpriteShaderHAL(); }
void ASpriteShaderHAL::InitialiseClass() {}
void ASpriteShaderHAL::DeinitialiseClass() {}
TClass ASpriteShaderHAL::ms_oClass("ASpriteShaderHAL", &ASpriteShader::ms_oClass, ASpriteShaderHAL::CreateTObject, ASpriteShaderHAL::CreateTObjectInPlace,
                       ASpriteShaderHAL::InitialiseClass, ASpriteShaderHAL::DeinitialiseClass, 0x10000,
                       sizeof(ASpriteShaderHAL), 16);

ASpriteShaderHAL::~ASpriteShaderHAL() {}

TClass *ASpriteMaterialHAL::GetClass() const { return &ms_oClass; }
TObject *ASpriteMaterialHAL::CreateTObject() { return (TObject *)new ASpriteMaterialHAL(); }
TObject *ASpriteMaterialHAL::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ASpriteMaterialHAL(); }
void ASpriteMaterialHAL::InitialiseClass() {}
void ASpriteMaterialHAL::DeinitialiseClass() {}
TClass ASpriteMaterialHAL::ms_oClass("ASpriteMaterialHAL", &ASpriteMaterial::ms_oClass, ASpriteMaterialHAL::CreateTObject, ASpriteMaterialHAL::CreateTObjectInPlace,
                       ASpriteMaterialHAL::InitialiseClass, ASpriteMaterialHAL::DeinitialiseClass, 0x10000,
                       sizeof(ASpriteMaterialHAL), 4);

ASpriteMaterialHAL::~ASpriteMaterialHAL() {}

TClass *ASpriteMeshHAL::GetClass() const { return &ms_oClass; }
TObject *ASpriteMeshHAL::CreateTObject() { return (TObject *)new ASpriteMeshHAL(); }
TObject *ASpriteMeshHAL::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ASpriteMeshHAL(); }
void ASpriteMeshHAL::InitialiseClass() {}
void ASpriteMeshHAL::DeinitialiseClass() {}
TClass ASpriteMeshHAL::ms_oClass("ASpriteMeshHAL", &ASpriteMesh::ms_oClass, ASpriteMeshHAL::CreateTObject, ASpriteMeshHAL::CreateTObjectInPlace,
                       ASpriteMeshHAL::InitialiseClass, ASpriteMeshHAL::DeinitialiseClass, 0x10000,
                       sizeof(ASpriteMeshHAL), 4);

void ASpriteShaderHAL::Unk7F036B5C(TINT a_iUnk) {}
void ASpriteShaderHAL::Unk7F036B60(TINT a_iUnk) {}
void ASpriteShaderHAL::Unk7F036B64(TINT a_iUnk) {}
void ASpriteShaderHAL::Unk7F036B68(TINT a_iUnk) {}
void ASpriteShaderHAL::Unk7F036B6C(TINT a_iUnk) {}
void ASpriteShaderHAL::Unk7F036B70(TINT a_iUnk, TINT a_iUnk2) {}
void ASpriteShaderHAL::Unk7F036B74(TINT a_iUnk, TINT a_iUnk2) {}
void ASpriteShaderHAL::Unk7F036B78(TINT a_iUnk) {}
void ASpriteShaderHAL::Unk7F036B7C(TINT a_iUnk) {}
void ASpriteShaderHAL::Unk7F036BA0() {}
void ASpriteShaderHAL::Render(void *a_pRenderPacket) {}
void ASpriteShaderHAL::Flush() {}
void ASpriteShaderHAL::StartFlush() {}
void ASpriteShaderHAL::EndFlush() {}
void ASpriteShaderHAL::Unk7F036BA4(TINT a_iUnk) {}
void ASpriteShaderHAL::Unk7F036BA8() {}
void ASpriteShaderHAL::Unk7F036BAC() {}

void ASpriteMaterialHAL::PreRender() {}
void ASpriteMaterialHAL::PostRender() {}

TBOOL ASpriteMeshHAL::Render() { return TTRUE; }
