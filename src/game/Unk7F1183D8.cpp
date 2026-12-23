// Registers class ATucker.
// Partly decompiled: some class layouts may still be placeholders of the right size.
#include <new>
#include "toshi/TObject.h"

struct AEntityTRBData {
    TUINT8 m_aUnk[0x4];
    const TCHAR *m_szModelName;
};

struct AEntityTypeData {
    TUINT8 m_aUnk[0x14];
    AEntityTRBData *m_pTRBData;
};

class AVisibleEntity : public TObject {
public:
    AVisibleEntity() __asm__("fn_7F0CBD9C");
    virtual ~AVisibleEntity();

    virtual void Unk7F0CC0A4() __asm__("fn_7F0CC0A4");
    virtual void Unk7F0CC204() __asm__("fn_7F0CC204");
    virtual void Create() __asm__("fn_7F0CBEE0");
    virtual void PostCreate() __asm__("PostCreate__11ABaseEntity");
    virtual void Destroy() __asm__("Destroy__11ABaseEntity");
    virtual void OnDataLoad() __asm__("OnDataLoad__11ABaseEntity");
    virtual void ProcessParams() __asm__("fn_7F0C23A4");
    virtual void GetAnimationSpeed() __asm__("fn_7F0C27FC");
    virtual void Unk7F0CC2B0() __asm__("fn_7F0CC2B0");
    virtual void SetPosition() __asm__("fn_7F0C2838");
    virtual void SetFacing() __asm__("fn_7F0C2870");
    virtual void SetMatrix() __asm__("fn_7F0C289C");
    virtual void Unk7F0CC3F0() __asm__("fn_7F0CC3F0");
    virtual void Unk7F0CC3F8() __asm__("fn_7F0CC3F8");
    virtual void GetPathfinding() __asm__("GetPathfinding__11ABaseEntity");
    virtual void Unk7F0CC400() __asm__("fn_7F0CC400");
    virtual void Unk7F0C2938() __asm__("HandleEntityIO__11ABaseEntityP11ABaseEntityRC15AEntityIOPacket");
    virtual void GetReactionForce() __asm__("fn_7F0C293C");
    virtual void Unk7F0C296C() __asm__("OnTouched__11ABaseEntityPvN21");
    virtual void Unk7F0CC1B8() __asm__("fn_7F0CC1B8");
    virtual void GetCollisionObject() __asm__("GetCollisionObject__11ABaseEntity");
    virtual void GetStepUpHeight() __asm__("fn_7F0C297C");
    virtual void HandleFallenThroughWorld() __asm__("HandleFallenThroughWorld__11ABaseEntity");
    virtual void SetBBox() __asm__("fn_7F0C2284");
    virtual void GetBasePosition() __asm__("fn_7F0C29C4");
    virtual void Unk7F0C2990() __asm__("Unk7F0C2990__11ABaseEntity");
    virtual void Unk7F0C2998() __asm__("Unk7F0C2998__11ABaseEntity");
    virtual void Unk7F0C29A0() __asm__("fn_7F0C29A0");
    virtual void Unk7F0C29AC() __asm__("Unk7F0C29AC__11ABaseEntity");
    virtual void Unk7F0C29B4() __asm__("Unk7F0C29B4__11ABaseEntity");
    virtual void Unk7F0C22DC() __asm__("fn_7F0C22DC");
    virtual void OnLeaveState() __asm__("OnLeaveState__11ABaseEntityi");
    virtual void OnEnterState() __asm__("OnEnterState__11ABaseEntityi");
    virtual void Unk7F0CC408() __asm__("fn_7F0CC408");
    virtual const TCHAR *GetModelName() = 0;

    void SetState(TINT a_iState) __asm__("fn_7F0C2090");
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
    return m_pTypeData->m_pTRBData->m_szModelName;
}

TFLOAT ATucker::UnkStripped() { return -1.0f; }
