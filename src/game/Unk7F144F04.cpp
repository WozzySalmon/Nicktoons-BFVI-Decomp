// Registers class APointLight.
// Partly decompiled: some class layouts may still be placeholders of the right size.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"
#include "toshi/T2DList.h"
#include "toshi/TVector4.h"
#include "game/ABaseEntity.h"

class ALightNode;
class ABaseEntity;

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
    virtual void Unk7F0C27F4() __asm__("Unk7F0C27F4__6ALight");
    virtual void Unk7F0C23A4(TUnk7F069E78 *a_pBlock) __asm__("Unk7F0C23A4__6ALightP12TUnk7F069E78");
    virtual void Unk7F0C2970() __asm__("Unk7F0C2970__6ALight");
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

    virtual void Unk7F0C210C(TFLOAT a_fDelta) __asm__("fn_7F145258");
    virtual void Unk7F0C27F4() __asm__("fn_7F145214");
    virtual void Unk7F0C23A4(TUnk7F069E78 *a_pBlock) __asm__("fn_7F145238");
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
