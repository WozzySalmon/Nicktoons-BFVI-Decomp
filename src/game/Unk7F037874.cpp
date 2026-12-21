// Stub written by tools/gen_class_stubs.py: only the registration of
// classes ASkinShader, ASkinMaterial and ASkinMesh: the TClass object, GetClass, the functions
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

class TMesh {
public:
    static TClass ms_oClass;
};

class ASkinShader {
    TDECLARE_CLASS();

public:
    virtual void EnableRenderEnvMap(TBOOL a_bEnable);
    virtual TBOOL IsHighEndSkinning();
    virtual void EnableHighEndSkinning(TBOOL a_bEnable);
    virtual TBOOL IsCapableHighEndSkinning();
    virtual TBOOL IsLightScattering();
    virtual void SetLightScattering(TBOOL a_bEnable);
    virtual TBOOL IsAlphaBlendMaterial();
    virtual void SetAlphaBlendMaterial(TBOOL a_bEnable);
    virtual void EnableClouds(TBOOL a_bEnable);
    virtual TBOOL IsEnabledClouds();
    virtual TBOOL IsCapablePointLights();
    virtual void SetPointLights(TBOOL a_bEnable);
    virtual TBOOL IsPointLightsEnabled();

    TUINT8 m_aUnk[0x1c];
};

class ASkinMaterial : public TMaterial {
    TDECLARE_CLASS();

public:
    virtual ~ASkinMaterial();
    virtual void Unk7F037CEC(TINT a_iUnk, TINT a_iIndex) __asm__("fn_7F037CEC");

    TUINT8 m_aUnk[0x50];
};

class ASkinMesh {
    TDECLARE_CLASS();

    TUINT8 m_aUnk[0x14];
};

TDEFINE_CLASS_NORUNTIME(ASkinShader, TShader, 0x10000, 1);

TDEFINE_CLASS_NORUNTIME(ASkinMaterial, TMaterial, 0x10000, 1);

ASkinMaterial::~ASkinMaterial() {}

TDEFINE_CLASS_NORUNTIME(ASkinMesh, TMesh, 0x10000, 1);

inline void ASkinShader::EnableRenderEnvMap(TBOOL a_bEnable) {}
inline TBOOL ASkinShader::IsHighEndSkinning() { return TTRUE; }
inline void ASkinShader::EnableHighEndSkinning(TBOOL a_bEnable) {}
inline TBOOL ASkinShader::IsCapableHighEndSkinning() { return TTRUE; }
inline TBOOL ASkinShader::IsLightScattering() { return TFALSE; }
inline void ASkinShader::SetLightScattering(TBOOL a_bEnable) {}
inline TBOOL ASkinShader::IsAlphaBlendMaterial() { return TFALSE; }
inline void ASkinShader::SetAlphaBlendMaterial(TBOOL a_bEnable) {}
inline void ASkinShader::EnableClouds(TBOOL a_bEnable) {}
inline TBOOL ASkinShader::IsEnabledClouds() { return TFALSE; }
inline TBOOL ASkinShader::IsCapablePointLights() { return TFALSE; }
inline void ASkinShader::SetPointLights(TBOOL a_bEnable) {}
inline TBOOL ASkinShader::IsPointLightsEnabled() { return TFALSE; }

inline void ASkinMaterial::Unk7F037CEC(TINT, TINT) {}
