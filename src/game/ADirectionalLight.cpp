// Unit 0x7F144698-0x7F144914: ADirectionalLight, which sets the colour and direction of the world's light.
#include <new>
#include "toshi/TObject.h"
#include "game/AWorldLight.h"
#include "game/ALight.h"
#include "game/AEntityFlags.h"

TINT32 g_iNumDirectionalLights = 0;

class ADirectionalLight : public ALight {
    TDECLARE_CLASS();

public:
    ADirectionalLight();
    virtual ~ADirectionalLight();
    virtual void PostCreate();
    virtual void ProcessParams(AEntityParams *a_pProperties);
    virtual void LightEntity(ABaseEntity *a_pEntity);
    virtual void Unk38();
};

TClass *ADirectionalLight::GetClass() const { return &ms_oClass; }
TObject *ADirectionalLight::CreateTObject() { return (TObject *)new ADirectionalLight(); }
TObject *ADirectionalLight::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ADirectionalLight(); }
void ADirectionalLight::InitialiseClass() {}
void ADirectionalLight::DeinitialiseClass() {}

ADirectionalLight::ADirectionalLight() {
    g_iNumDirectionalLights++;
    AddFlags(AEntityFlags::FLAG_Asleep);
}

ADirectionalLight::~ADirectionalLight() {
    AWorldLight::ms_pSingleton->Reset();
    g_iNumDirectionalLights--;
}

void ADirectionalLight::PostCreate() {
    AWorldLight *pWorld = AWorldLight::ms_pSingleton;
    pWorld->SetDirection(GetTransform().AsBasisVector4(BASISVECTOR_FORWARD));
    pWorld->SetColour(m_uiColour);
}

void ADirectionalLight::ProcessParams(AEntityParams *a_pProperties) {
    ALight::ProcessParams(a_pProperties);
}

TClass ADirectionalLight::ms_oClass("ADirectionalLight", &ALight::ms_oClass, ADirectionalLight::CreateTObject, ADirectionalLight::CreateTObjectInPlace,
                       ADirectionalLight::InitialiseClass, ADirectionalLight::DeinitialiseClass, 0x0,
                       sizeof(ADirectionalLight), 16);

inline void ADirectionalLight::LightEntity(ABaseEntity *a_pEntity) {}
inline void ADirectionalLight::Unk38() {}
