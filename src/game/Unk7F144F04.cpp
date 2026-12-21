// Stub written by tools/gen_class_stubs.py: only the registration of
// class APointLight: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"
#include "toshi/T2DList.h"
#include "toshi/TVector4.h"

class ALightNode;
class ABaseEntity;

class ABaseEntity : public TObject {
public:
    virtual ~ABaseEntity();
    virtual void Unk3(TFLOAT a_fDelta) __asm__("fn_7F0C210C");
    virtual void Unk4(TINT a_iArg) __asm__("OnLODChanging__11ABaseEntityi");
    virtual void Unk5() __asm__("fn_7F0C211C");
    virtual void Unk6() __asm__("PostCreate__11ABaseEntity");
    virtual void Unk7() __asm__("Destroy__11ABaseEntity");
    virtual void Unk8() __asm__("OnDataLoad__11ABaseEntity");
    virtual void Unk9(void *a_pProperties) __asm__("fn_7F0C23A4");
    virtual TFLOAT Unk10() __asm__("fn_7F0C27FC");
    virtual void Unk11(TBOOL a_bValue) __asm__("fn_7F0C2808");
    virtual void Unk12(const TVector4 &a_rcVec) __asm__("fn_7F0C2838");
    virtual void Unk13(void *a_pOut) __asm__("fn_7F0C2870");
    virtual void Unk14(const void *a_pIn) __asm__("fn_7F0C289C");
    virtual void *GetModelComponent() __asm__("GetModelComponent__11ABaseEntity");
    virtual TINT Unk16() __asm__("Unk7F0C2920__11ABaseEntity");
    virtual TINT Unk17() __asm__("Unk7F0C2928__11ABaseEntity");
    virtual TINT Unk18() __asm__("Unk7F0C2930__11ABaseEntity");
    virtual void Unk19(TINT a_iArg, void *a_pData) __asm__("HandleEntityIO__11ABaseEntityP11ABaseEntityRC15AEntityIOPacket");
    virtual void Unk20(void *a_pOut) __asm__("fn_7F0C293C");
    virtual void Unk21(void *a_pData) __asm__("OnTouched__11ABaseEntityPvN21");
    virtual void Unk22() __asm__("PreRenderUpdate__11ABaseEntity");
    virtual TBOOL Unk23() __asm__("Unk7F0C2974__11ABaseEntity");
    virtual TFLOAT Unk24() __asm__("fn_7F0C297C");
    virtual TBOOL Unk25() __asm__("Unk7F0C2988__11ABaseEntity");
    virtual void Unk26(const TVector4 &a_rcVec) __asm__("fn_7F0C2284");
    virtual void Unk27(void *a_pOut) __asm__("fn_7F0C29C4");
    virtual TINT Unk28() __asm__("Unk7F0C2990__11ABaseEntity");
    virtual TINT Unk29() __asm__("Unk7F0C2998__11ABaseEntity");
    virtual void Unk30() __asm__("fn_7F0C29A0");
    virtual void Unk31() __asm__("Unk7F0C29AC__11ABaseEntity");
    virtual void Unk32() __asm__("Unk7F0C29B4__11ABaseEntity");
    virtual TBOOL Unk33() __asm__("fn_7F0C22DC");
    virtual void Unk34(TINT a_iArg) __asm__("OnLeaveState__11ABaseEntityi");
    virtual void Unk35(TINT a_iArg) __asm__("OnEnterState__11ABaseEntityi");

    TUINT8 m_aUnk04[0x3c];
    TVector4 m_vPosition;
    TUINT8 m_aUnk50[0x18];
    TFLOAT m_fUnk68;
    TUINT8 m_aUnk6C[0x4];
    TUINT32 *m_puiFlags;
    TUINT8 m_aUnk74[0x1c];
};

typedef T2DList<ALightNode> TLightList;

class ALightNode : public TLightList::Node {
public:
    ALightNode() __asm__("fn_7F144F04");
    ~ALightNode() {}

    ABaseEntity *m_pEntity;
};

class ALight : public ABaseEntity {
public:
    static TClass ms_oClass;

    virtual ~ALight();
    virtual void Unk6() __asm__("Unk6__6ALight");
    virtual void Unk9(void *a_pBlock) __asm__("Unk9__6ALightPv");
    virtual void Unk22() __asm__("Unk22__6ALight");
    virtual void Unk36() __asm__("fn_7F144BC4");
    virtual void Unk37(ABaseEntity *a_pEntity) = 0;
    virtual void Unk38() = 0;

    TUINT32 m_uiColour;
    TUINT32 m_uiFlags;
    TFLOAT m_fRadius;
    T2DList<ALightNode> m_oList;
    TUINT8 m_aUnkA4[0xc];
};

class TUnk7F144F04 {
public:
    void Unk7F14500C(TFLOAT a_fDelta);

    ALight *m_apLights[20];
    TINT m_iNumLights;
    TINT m_iLightIndex;
    ALightNode m_aNodes[32];
    T2DList<ALightNode> m_oList;
};

extern TUnk7F144F04 *lbl_801355BC;

class APointLight : public ALight {
    TDECLARE_CLASS();

public:
    virtual ~APointLight();

    APointLight() __asm__("fn_7F145198");

    virtual void Unk3(TFLOAT a_fDelta) __asm__("fn_7F145258");
    virtual void Unk6() __asm__("fn_7F145214");
    virtual void Unk9(void *a_pBlock) __asm__("fn_7F145238");
    virtual void Unk37(ABaseEntity *a_pEntity) __asm__("fn_7F145278");
    virtual void Unk38() __asm__("fn_7F145234");
};

TClass *APointLight::GetClass() const { return &ms_oClass; }
TObject *APointLight::CreateTObject() { return (TObject *)new APointLight(); }
TObject *APointLight::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APointLight(); }
void APointLight::InitialiseClass() {}
void APointLight::DeinitialiseClass() {}
TClass APointLight::ms_oClass("APointLight", &ALight::ms_oClass, APointLight::CreateTObject, APointLight::CreateTObjectInPlace,
                       APointLight::InitialiseClass, APointLight::DeinitialiseClass, 0x0,
                       sizeof(APointLight), 16);

APointLight::~APointLight() {}

void TUnk7F144F04::Unk7F14500C(TFLOAT a_fDelta)
{
    if (m_iNumLights != 0) {
        ALight *pLight = m_apLights[m_iLightIndex];
        pLight->Unk36();
        if (++m_iLightIndex >= m_iNumLights) {
            m_iLightIndex = 0;
        }
    }
}
