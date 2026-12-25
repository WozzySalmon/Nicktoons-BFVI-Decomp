// Class ADirectionalLight: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"
#include "game/AWorldLight.h"


class AEntityParams;

extern TINT32 g_iNumDirectionalLights;

class ABaseEntity : public TObject {
public:
    virtual ~ABaseEntity();

    virtual void v3() __asm__("Tick__11ABaseEntityf");
    virtual void v4() __asm__("OnLODChanging__11ABaseEntityi");
    virtual void v5() __asm__("Create__11ABaseEntity");
    virtual void PostCreate() __asm__("PostCreate__11ABaseEntity");
    virtual void v7() __asm__("Destroy__11ABaseEntity");
    virtual void v8() __asm__("OnDataLoad__11ABaseEntity");
    virtual void ProcessParams(AEntityParams *a_pProperties) __asm__("ProcessParams__11ABaseEntityP13AEntityParams");
    virtual void v10() __asm__("GetAnimationSpeed__11ABaseEntity");
    virtual void v11() __asm__("SetVisible__11ABaseEntityi");
    virtual void v12() __asm__("SetPosition__11ABaseEntityRC8TVector4");
    virtual void v13() __asm__("SetFacing__11ABaseEntityRC8TVector4");
    virtual void v14() __asm__("SetMatrix__11ABaseEntityRC9TMatrix44");
    virtual void v15() __asm__("GetModelComponent__11ABaseEntity");
    virtual void v16() __asm__("GetPoseController__11ABaseEntity");
    virtual void v17() __asm__("GetPathfinding__11ABaseEntity");
    virtual void v18() __asm__("GetStateComponent__11ABaseEntity");
    virtual void v19() __asm__("HandleEntityIO__11ABaseEntityP11ABaseEntityRC15AEntityIOPacket");
    virtual void v20() __asm__("GetReactionForce__11ABaseEntityPvP11ABaseEntity");
    virtual void v21() __asm__("OnTouched__11ABaseEntityPvN21");
    virtual void v22() __asm__("PreRenderUpdate__11ABaseEntity");
    virtual void v23() __asm__("GetCollisionObject__11ABaseEntity");
    virtual void v24() __asm__("GetStepUpHeight__11ABaseEntity");
    virtual void v25() __asm__("HandleFallenThroughWorld__11ABaseEntity");
    virtual void v26() __asm__("SetBBox__11ABaseEntityG8TVector4");
    virtual void v27() __asm__("GetBasePosition__11ABaseEntity");
    virtual void v28() __asm__("IsInteractable__11ABaseEntity");
    virtual void v29() __asm__("GetInteractionPriority__11ABaseEntity");
    virtual void v30() __asm__("GetInteractionRadius__11ABaseEntity");
    virtual void v31() __asm__("IsTargetable__11ABaseEntity");
    virtual void v32() __asm__("GetTargettingPriority__11ABaseEntity");
    virtual void v33() __asm__("DoLevelEvent__11ABaseEntity");
    virtual void v34() __asm__("OnLeaveState__11ABaseEntityi");
    virtual void v35() __asm__("OnEnterState__11ABaseEntityi");

    TUINT8 m_aUnk04[0x2c];
    TUINT8 m_aUnk30[0x10];
    TUINT8 m_aUnk40[0x30];
    TUINT32 *m_pUnk70;
    TUINT8 m_aUnk74[0x1c];
};

class ALight : public ABaseEntity {
    TDECLARE_CLASS();

public:
    ALight() __asm__("__6ALight");
    virtual ~ALight();

    virtual void PostCreate() __asm__("PostCreate__6ALight");
    virtual void ProcessParams(AEntityParams *a_pProperties) __asm__("ProcessParams__6ALightP13AEntityParams");
    virtual void v22() __asm__("PreRenderUpdate__6ALight");
    virtual void v36() __asm__("FindEntities__6ALight");
    virtual void LightEntity(ABaseEntity *a_pEntity) = 0;
    virtual void v38() = 0;

    TUINT32 m_uiColor;
    TUINT32 m_uiUnk94;
    TFLOAT m_fUnk98;
    TUINT8 m_aUnk9c[0x14];
};

class ADirectionalLight : public ALight {
    TDECLARE_CLASS();

public:
    ADirectionalLight();
    virtual ~ADirectionalLight();
    virtual void PostCreate();
    virtual void ProcessParams(AEntityParams *a_pProperties);
    virtual void LightEntity(ABaseEntity *a_pEntity);
    virtual void v38() __asm__("fn_7F1448B8");
};

TClass *ADirectionalLight::GetClass() const { return &ms_oClass; }
TObject *ADirectionalLight::CreateTObject() { return (TObject *)new ADirectionalLight(); }
TObject *ADirectionalLight::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ADirectionalLight(); }
void ADirectionalLight::InitialiseClass() {}
void ADirectionalLight::DeinitialiseClass() {}

ADirectionalLight::ADirectionalLight() {
    g_iNumDirectionalLights++;
    *m_pUnk70 |= 0x4000;
}

ADirectionalLight::~ADirectionalLight() {
    AWorldLight::ms_pSingleton->Reset();
    g_iNumDirectionalLights--;
}

void ADirectionalLight::PostCreate() {
    AWorldLight *pWorld = AWorldLight::ms_pSingleton;
    pWorld->SetDirection(*(TVector4 *)m_aUnk30);
    pWorld->SetColour(m_uiColor);
}

void ADirectionalLight::ProcessParams(AEntityParams *a_pProperties) {
    ALight::ProcessParams(a_pProperties);
}

TClass ADirectionalLight::ms_oClass("ADirectionalLight", &ALight::ms_oClass, ADirectionalLight::CreateTObject, ADirectionalLight::CreateTObjectInPlace,
                       ADirectionalLight::InitialiseClass, ADirectionalLight::DeinitialiseClass, 0x0,
                       sizeof(ADirectionalLight), 16);

inline void ADirectionalLight::LightEntity(ABaseEntity *a_pEntity) {}
inline void ADirectionalLight::v38() {}
