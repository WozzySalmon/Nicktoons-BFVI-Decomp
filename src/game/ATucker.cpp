// Registers class ATucker.
// Partly decompiled: some class layouts may still be placeholders of the right size.
#include <new>
#include "toshi/TObject.h"
#include "game/AEntityTypeData.h"

struct AEntityTRBData {
    TUINT8 m_aUnk[0x4];
    const TCHAR *m_szModelName;
};

class AVisibleEntity : public TObject {
public:
    AVisibleEntity() __asm__("__14AVisibleEntity");
    virtual ~AVisibleEntity();

    virtual void AVisibleEntity_Tick() __asm__("Tick__14AVisibleEntityf");
    virtual void AVisibleEntity_OnLODChanging() __asm__("OnLODChanging__14AVisibleEntityi");
    virtual void Create() __asm__("Create__14AVisibleEntity");
    virtual void PostCreate() __asm__("PostCreate__11ABaseEntity");
    virtual void Destroy() __asm__("Destroy__11ABaseEntity");
    virtual void OnDataLoad() __asm__("OnDataLoad__11ABaseEntity");
    virtual void ProcessParams() __asm__("ProcessParams__11ABaseEntityP13AEntityParams");
    virtual void GetAnimationSpeed() __asm__("GetAnimationSpeed__11ABaseEntity");
    virtual void AVisibleEntity_SetVisible() __asm__("SetVisible__14AVisibleEntityi");
    virtual void SetPosition() __asm__("SetPosition__11ABaseEntityRC8TVector4");
    virtual void SetFacing() __asm__("SetFacing__11ABaseEntityRC8TVector4");
    virtual void SetMatrix() __asm__("SetMatrix__11ABaseEntityRC9TMatrix44");
    virtual void AVisibleEntity_GetModelComponent() __asm__("GetModelComponent__14AVisibleEntity");
    virtual void AVisibleEntity_GetPoseController() __asm__("GetPoseController__14AVisibleEntity");
    virtual void GetPathfinding() __asm__("GetPathfinding__11ABaseEntity");
    virtual void AVisibleEntity_GetStateComponent() __asm__("GetStateComponent__14AVisibleEntity");
    virtual void ABaseEntity_HandleEntityIO() __asm__("HandleEntityIO__11ABaseEntityP11ABaseEntityRC15AEntityIOPacket");
    virtual void GetReactionForce() __asm__("GetReactionForce__11ABaseEntityPvP11ABaseEntity");
    virtual void ABaseEntity_OnTouched() __asm__("OnTouched__11ABaseEntityPvN21");
    virtual void AVisibleEntity_PreRenderUpdate() __asm__("PreRenderUpdate__14AVisibleEntity");
    virtual void GetCollisionObject() __asm__("GetCollisionObject__11ABaseEntity");
    virtual void GetStepUpHeight() __asm__("GetStepUpHeight__11ABaseEntity");
    virtual void HandleFallenThroughWorld() __asm__("HandleFallenThroughWorld__11ABaseEntity");
    virtual void SetBBox() __asm__("SetBBox__11ABaseEntityG8TVector4");
    virtual void GetBasePosition() __asm__("GetBasePosition__11ABaseEntity");
    virtual void IsInteractable() __asm__("IsInteractable__11ABaseEntity");
    virtual void GetInteractionPriority() __asm__("GetInteractionPriority__11ABaseEntity");
    virtual void GetInteractionRadius() __asm__("GetInteractionRadius__11ABaseEntity");
    virtual void IsTargetable() __asm__("IsTargetable__11ABaseEntity");
    virtual void GetTargettingPriority() __asm__("GetTargettingPriority__11ABaseEntity");
    virtual void DoLevelEvent() __asm__("DoLevelEvent__11ABaseEntity");
    virtual void OnLeaveState() __asm__("OnLeaveState__11ABaseEntityi");
    virtual void OnEnterState() __asm__("OnEnterState__11ABaseEntityi");
    virtual void GetFXBreakpointComponent() __asm__("GetFXBreakpointComponent__14AVisibleEntity");
    virtual const TCHAR *GetModelName() = 0;

    void SetState(TINT a_iState) __asm__("SetState__11ABaseEntityi");
    static TClass ms_oClass;

protected:
    TUINT8 m_aUnk[0x74];
    AEntityTypeData *m_pTypeData;
    TUINT8 m_aUnk2[0xa4];
};

class ATucker : public AVisibleEntity {
    TDECLARE_CLASS();

public:
    ATucker();
    virtual ~ATucker();
    virtual void Create();
    virtual const TCHAR *GetModelName();
    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left
};

TClass *ATucker::GetClass() const { return &ms_oClass; }
TObject *ATucker::CreateTObject() { return (TObject *)new ATucker(); }
TObject *ATucker::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ATucker(); }
void ATucker::InitialiseClass() {}
void ATucker::DeinitialiseClass() {}
TClass ATucker::ms_oClass("ATucker", &AVisibleEntity::ms_oClass, ATucker::CreateTObject, ATucker::CreateTObjectInPlace,
                       ATucker::InitialiseClass, ATucker::DeinitialiseClass, 0x10000,
                       sizeof(ATucker), 16);

ATucker::ATucker() {}

ATucker::~ATucker() {}

void ATucker::Create()
{
    AVisibleEntity::Create();
    SetState(0);
}

const TCHAR *ATucker::GetModelName()
{
    return ((AEntityTRBData *)m_pTypeData->m_pMain)->m_szModelName;
}

TFLOAT ATucker::UnkStripped() { return -1.0f; }
