// Stub written by tools/gen_class_stubs.py: only the registration of
// classes AWorldShader, AWorldMaterial and AWorldMesh: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class TShader {
public:
    static TClass ms_oClass;
};

class TMaterial : public TObject {
public:
    virtual ~TMaterial();
    static TClass ms_oClass;
};

class AMesh {
public:
    static TClass ms_oClass;
};

class AWorldShader {
    TDECLARE_CLASS();

public:
    virtual void EnableRenderEnvMap(TBOOL a_bEnable);
    virtual TBOOL IsHighEndSkinning();
    virtual void EnableHighEndSkinning(TBOOL a_bEnable);
    virtual TBOOL IsCapableHighEndSkinning();
    virtual TBOOL IsLightScattering();
    virtual void SetLightScattering(TBOOL a_bEnable);
    virtual TBOOL IsAlphaBlendMaterial();
    virtual void SetAlphaBlendMaterial(TBOOL a_bIsAlphaBlendMaterial);
    virtual const TCHAR *GetShaderPrefix();

    TUINT8 m_aUnk[0x18];
};

class AWorldMaterial : public TMaterial {
    TDECLARE_CLASS();

public:
    virtual ~AWorldMaterial();
    virtual void Unk7F039FC4(TINT a_iStage);

    TUINT8 m_aUnk[0x6c];
};

class AWorldMesh {
    TDECLARE_CLASS();

    TUINT8 m_aUnk[0x14];
};

TDEFINE_CLASS_NORUNTIME(AWorldShader, TShader, 0x10000, 1);

TDEFINE_CLASS_NORUNTIME(AWorldMaterial, TMaterial, 0x10000, 1);

AWorldMaterial::~AWorldMaterial() {}

void AWorldShader::EnableRenderEnvMap(TBOOL a_bEnable) {}

TBOOL AWorldShader::IsHighEndSkinning() { return TTRUE; }

void AWorldShader::EnableHighEndSkinning(TBOOL a_bEnable) {}

TBOOL AWorldShader::IsCapableHighEndSkinning() { return TTRUE; }

TBOOL AWorldShader::IsLightScattering() { return TFALSE; }

void AWorldShader::SetLightScattering(TBOOL a_bEnable) {}

TBOOL AWorldShader::IsAlphaBlendMaterial() { return TFALSE; }

void AWorldShader::SetAlphaBlendMaterial(TBOOL a_bIsAlphaBlendMaterial) {}

const TCHAR *AWorldShader::GetShaderPrefix() { return "ws_"; }

void AWorldMaterial::Unk7F039FC4(TINT a_iStage) {}

TDEFINE_CLASS_NORUNTIME(AWorldMesh, AMesh, 0x10000, 1);
