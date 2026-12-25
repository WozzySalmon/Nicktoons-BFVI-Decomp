// Registers class APropTramp.
// Partly decompiled: some class layouts may still be placeholders of the right size.
#include <new>
#include "toshi/TObject.h"
#include "game/AEntityParams.h"
#include "toshi/TPropFlags.h"

class APropPrimary : public TObject {
public:
    virtual void Tick(TFLOAT a_fDeltaTime) __asm__("Tick__5APropf");
    virtual void AVisibleEntity_OnLODChanging() __asm__("OnLODChanging__14AVisibleEntityi");
    virtual void AProp_Create() __asm__("Create__5AProp");
    virtual void AProp_PostCreate() __asm__("PostCreate__5AProp");
    virtual void Destroy() __asm__("Destroy__11ABaseEntity");
    virtual void OnDataLoad() __asm__("OnDataLoad__11ABaseEntity");
    virtual void ProcessParams(void *a_pProps) __asm__("ProcessParams__5APropP13AEntityParams");
    virtual void GetAnimationSpeed() __asm__("GetAnimationSpeed__11ABaseEntity");
    virtual void AVisibleEntity_SetVisible() __asm__("SetVisible__14AVisibleEntityi");
    virtual void AProp_SetPosition() __asm__("SetPosition__5APropRC8TVector4");
    virtual void SetFacing() __asm__("SetFacing__11ABaseEntityRC8TVector4");
    virtual void AProp_SetMatrix() __asm__("SetMatrix__5APropRC9TMatrix44");
    virtual void AVisibleEntity_GetModelComponent() __asm__("GetModelComponent__14AVisibleEntity");
    virtual void AVisibleEntity_GetPoseController() __asm__("GetPoseController__14AVisibleEntity");
    virtual void GetPathfinding() __asm__("GetPathfinding__11ABaseEntity");
    virtual void AVisibleEntity_GetStateComponent() __asm__("GetStateComponent__14AVisibleEntity");
    virtual void HandleEntityIO(void *a_pArg, void *a_pEvent) __asm__("HandleEntityIO__11ABaseEntityP11ABaseEntityRC15AEntityIOPacket");
    virtual void GetReactionForce() __asm__("GetReactionForce__11ABaseEntityPvP11ABaseEntity");
    virtual void ABaseEntity_OnTouched() __asm__("OnTouched__11ABaseEntityPvN21");
    virtual void AVisibleEntity_PreRenderUpdate() __asm__("PreRenderUpdate__14AVisibleEntity");
    virtual void AProp_GetCollisionObject() __asm__("GetCollisionObject__5AProp");
    virtual void GetStepUpHeight() __asm__("GetStepUpHeight__11ABaseEntity");
    virtual void HandleFallenThroughWorld() __asm__("HandleFallenThroughWorld__11ABaseEntity");
    virtual void AProp_SetBBox() __asm__("SetBBox__5APropG8TVector4");
    virtual void AProp_GetBasePosition() __asm__("GetBasePosition__5AProp");
    virtual void IsInteractable() __asm__("IsInteractable__11ABaseEntity");
    virtual void GetInteractionPriority() __asm__("GetInteractionPriority__11ABaseEntity");
    virtual void GetInteractionRadius() __asm__("GetInteractionRadius__11ABaseEntity");
    virtual void IsTargetable() __asm__("IsTargetable__11ABaseEntity");
    virtual void AProp_GetTargettingPriority() __asm__("GetTargettingPriority__5AProp");
    virtual void DoLevelEvent() __asm__("DoLevelEvent__11ABaseEntity");
    virtual void OnLeaveState() __asm__("OnLeaveState__11ABaseEntityi");
    virtual void OnEnterState() __asm__("OnEnterState__11ABaseEntityi");
    virtual void GetFXBreakpointComponent() __asm__("GetFXBreakpointComponent__14AVisibleEntity");
    virtual void AProp_GetModelName() __asm__("GetModelName__5AProp");
    virtual void SetMesh() __asm__("SetMesh__5APropPCc");

    TUINT8 m_aUnk0[0x6c]; // 0x4..0x6f
    TPropFlags *m_pFlags;  // 0x70
    TUINT8 m_aUnk1[0xac];  // 0x74..0x11f
};

class APropSecondary {
public:
    virtual ~APropSecondary();
    virtual void ProcessParams(void *a_pProps) __asm__("ProcessParams__5APropP13AEntityParams");
    virtual void AProp_PostCreate() __asm__("PostCreate__5AProp");
    virtual void TriggerAllTargets() __asm__("TriggerAllTargets__12ATriggerUtilP11ABaseEntity");
    virtual void SendMessage10() __asm__("SendMessage10__12ATriggerUtilP11ABaseEntity");
    virtual void GetMessageToSend() __asm__("GetMessageToSend__12ATriggerUtil");

    void *m_pSelf; // 0x0
};

class AProp : public APropPrimary, public APropSecondary {
public:
    static TClass ms_oClass;

    AProp() __asm__("__5AProp");
    virtual ~AProp();
    virtual void ProcessParams(void *a_pProps) __asm__("ProcessParams__5APropP13AEntityParams");

    TINT CreateManualAnimation(const TCHAR *a_szName) __asm__("CreateManualAnimation__5APropPCc");
    void AddManualAnimation(TINT a_iAnim, TFLOAT a_fStart, TFLOAT a_fTime, TFLOAT a_fBlendIn, TFLOAT a_fBlendOut) __asm__("AddManualAnimation__5APropiffff");
    TBOOL IsManualAnimationFinished(TINT a_iAnim) __asm__("IsManualAnimationFinished__5APropi");

    TUINT8 m_aUnk[0x18]; // 0x128..0x13f
};

class TWatcherBaseData {
public:
    void *m_pOwner; // 0x0
    TINT m_iCount;  // 0x4
};

class ABaseEntity;

class TWatcherPoly : public TWatcherBaseData {
public:
    virtual ~TWatcherPoly();
    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void ResetComponent();
    virtual TINT IsEnabled();
    virtual void HandleEntityIO();
    virtual void FindAnimations();
};

class ABounceMatComponent : public TWatcherPoly {
public:
    ABounceMatComponent(void *a_pParent) __asm__("__19ABounceMatComponentP11ABaseEntity");
    void AddEntity(void *a_pArg) __asm__("AddEntity__19ABounceMatComponentP11ABaseEntity");

    TUINT8 m_aUnk[0x1c]; // 0xc..0x27
};

class TCollisionMaterial {
public:
    TUINT8 m_aUnk[0x20];
    const TCHAR *m_szName; // 0x20
};

class TCollisionEvent {
public:
    TINT m_iType; // 0x0
    TCollisionMaterial *m_pMaterial; // 0x4
};

TINT CompareName(const TCHAR *a_szA, const TCHAR *a_szB, TINT a_iFlag) __asm__("String8CompareNoCase__14TStringManagerPCcT1i");

class APropTramp : public AProp {
    TDECLARE_CLASS();

public:
    APropTramp();
    virtual ~APropTramp();
    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void ProcessParams(void *a_pProps);
    virtual void HandleEntityIO(void *a_pArg, void *a_pEvent);
    virtual void AProp_PostCreate() __asm__("PostCreate__5AProp");

    void Activate();

    TINT m_iState;                   // 0x140
    TINT m_iAnimIdleOff;             // 0x144
    TINT m_iAnimIdleOn;              // 0x148
    TINT m_iAnimActivate;            // 0x14c
    ABounceMatComponent *m_pBounceMat;         // 0x150
    TUINT8 m_aUnk[0xc];              // 0x154..0x15f
    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left
};

TClass *APropTramp::GetClass() const { return &ms_oClass; }
TObject *APropTramp::CreateTObject() { return (TObject *)new APropTramp(); }
TObject *APropTramp::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropTramp(); }
void APropTramp::InitialiseClass() {}
void APropTramp::DeinitialiseClass() {}
TClass APropTramp::ms_oClass("APropTramp", &AProp::ms_oClass, APropTramp::CreateTObject, APropTramp::CreateTObjectInPlace,
                       APropTramp::InitialiseClass, APropTramp::DeinitialiseClass, 0x10000,
                       sizeof(APropTramp), 16);

APropTramp::APropTramp()
    : AProp(), m_iState(0), m_iAnimIdleOff(-1), m_iAnimIdleOn(-1), m_iAnimActivate(-1)
{
    m_pFlags->m_uiFlags |= 0x100000;
    m_pBounceMat = new ABounceMatComponent(this);
}

APropTramp::~APropTramp()
{
    delete m_pBounceMat;
}

void APropTramp::ProcessParams(void *a_pProps)
{
    AProp::ProcessParams(a_pProps);

    TBOOL bTrampolineOn = TFALSE;
    ((AEntityParams *)a_pProps)->GetBoolValue(&bTrampolineOn, "TrampolineOn");
    m_iState = (bTrampolineOn == TTRUE) ? 2 : 0;

    m_pBounceMat->FindAnimations();
    m_iAnimIdleOff = CreateManualAnimation("anim_idleoff");
    m_iAnimIdleOn = CreateManualAnimation("anim_idleon");
    m_iAnimActivate = CreateManualAnimation("anim_activate");
    AddManualAnimation(m_iState == 0 ? m_iAnimIdleOff : m_iAnimIdleOn, 0.0f, 0.15f, 1.0f, 1.0f);
}

void APropTramp::HandleEntityIO(void *a_pArg, void *a_pEvent)
{
    TCollisionEvent *pEvent = (TCollisionEvent *)a_pEvent;
    if (pEvent->m_iType == 3) {
        if (CompareName(pEvent->m_pMaterial->m_szName, "mat", -1) == 0 && m_iState == 2)
            m_pBounceMat->AddEntity(a_pArg);
    } else if (pEvent->m_iType == 1) {
        Activate();
    }
}

void APropTramp::Activate()
{
    if (m_iState == 0) {
        AddManualAnimation(m_iAnimActivate, 0.0f, 0.15f, 1.0f, 1.0f);
        m_iState = 1;
    }
}

void APropTramp::Tick(TFLOAT a_fDeltaTime)
{
    AProp::Tick(a_fDeltaTime);
    m_pBounceMat->Tick(a_fDeltaTime);
    if (m_iState == 1) {
        if (IsManualAnimationFinished(m_iAnimActivate)) {
            AddManualAnimation(m_iAnimIdleOn, 0.0f, 0.15f, 1.0f, 1.0f);
            m_iState = 2;
        }
    }
}

TFLOAT APropTramp::UnkStripped() { return -1.0f; }
