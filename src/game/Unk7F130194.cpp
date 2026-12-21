// Unit game/Unk7F130194: class APropAIBarrier.
#include <new>
#include "toshi/TObject.h"

class AEntityParams;
class AEntityIOPacket;

// Collision proxy owned by an invisible entity (partial layout in this unit).
class ACollisionObject {
public:
    TUINT8 m_aUnk[0x8c];
    TUINT32 m_uiUnk8C;
};

class ABaseEntity : public TObject {
public:
    virtual void Unk4() __asm__("fn_7F0C210C");
    virtual void Unk5() __asm__("OnLODChanging__11ABaseEntityi");
    virtual void Unk6() __asm__("fn_7F0C211C");
    virtual void Unk7() __asm__("PostCreate__11ABaseEntity");
    virtual void Unk8() __asm__("Destroy__11ABaseEntity");
    virtual void Unk9() __asm__("OnDataLoad__11ABaseEntity");
    virtual void ProcessParams(const AEntityParams &a_rParams) __asm__("fn_7F0C23A4");
    virtual void Unk11() __asm__("fn_7F0C27FC");
    virtual void Unk12() __asm__("fn_7F0C2808");
    virtual void Unk13() __asm__("fn_7F0C2838");
    virtual void Unk14() __asm__("fn_7F0C2870");
    virtual void Unk15() __asm__("fn_7F0C289C");
    virtual void Unk16() __asm__("GetModelComponent__11ABaseEntity");
    virtual void Unk17() __asm__("Unk7F0C2920__11ABaseEntity");
    virtual void Unk18() __asm__("Unk7F0C2928__11ABaseEntity");
    virtual void Unk19() __asm__("Unk7F0C2930__11ABaseEntity");
    virtual void HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rPacket) __asm__("HandleEntityIO__11ABaseEntityP11ABaseEntityRC15AEntityIOPacket");
    virtual void Unk21() __asm__("fn_7F0C293C");
    virtual void Unk22() __asm__("OnTouched__11ABaseEntityPvN21");
    virtual void Unk23() __asm__("PreRenderUpdate__11ABaseEntity");
    virtual ACollisionObject *GetCollisionObject() __asm__("Unk7F0C2974__11ABaseEntity");
    virtual void Unk25() __asm__("fn_7F0C297C");
    virtual void Unk26() __asm__("Unk7F0C2988__11ABaseEntity");
    virtual void Unk27() __asm__("fn_7F0C2284");
    virtual void Unk28() __asm__("fn_7F0C29C4");
    virtual void Unk29() __asm__("Unk7F0C2990__11ABaseEntity");
    virtual void Unk30() __asm__("Unk7F0C2998__11ABaseEntity");
    virtual void Unk31() __asm__("fn_7F0C29A0");
    virtual void Unk32() __asm__("Unk7F0C29AC__11ABaseEntity");
    virtual void Unk33() __asm__("Unk7F0C29B4__11ABaseEntity");
    virtual void Unk34() __asm__("fn_7F0C22DC");
    virtual void Unk35() __asm__("OnLeaveState__11ABaseEntityi");
    virtual void Unk36() __asm__("OnEnterState__11ABaseEntityi");

    TUINT8 m_aUnk04[0x6c];
    TUINT32 *m_pUnk70;
    TUINT8 m_aUnk74[0x1c];
};

class AInvisibleEntity : public ABaseEntity {
public:
    AInvisibleEntity() __asm__("fn_7F0C95A4");
    virtual ~AInvisibleEntity();
    static TClass ms_oClass;

    virtual void Unk13() __asm__("fn_7F0C9724");
    virtual void Unk15() __asm__("fn_7F0C97F4");
    virtual ACollisionObject *GetCollisionObject() __asm__("Unk7F0C9A40__16AInvisibleEntity");
    virtual void Unk27() __asm__("fn_7F0C9684");

    ACollisionObject *m_pCollisionObject;
    TUINT8 m_aUnk94[0xc];
};

class APropAIBarrier : public AInvisibleEntity {
    TDECLARE_CLASS();

public:
    virtual ~APropAIBarrier();

    APropAIBarrier();

    virtual void ProcessParams(const AEntityParams &a_rParams);
    virtual void HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rPacket);

    TBOOL m_bBlockNPC;
    TBOOL m_bBlockEnemies;
    TUINT8 m_aUnkA8[8];
    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left
};

TBOOL fn_7F0C8EF8(const AEntityParams &a_rParams, TBOOL &a_rOut, const TCHAR *a_szName) __asm__("Unk7F0C8EF8__12TUnk7F069E78PiPCc");

TClass *APropAIBarrier::GetClass() const { return &ms_oClass; }
TObject *APropAIBarrier::CreateTObject() { return (TObject *)new APropAIBarrier(); }
TObject *APropAIBarrier::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropAIBarrier(); }
void APropAIBarrier::InitialiseClass() {}
void APropAIBarrier::DeinitialiseClass() {}
TClass APropAIBarrier::ms_oClass("APropAIBarrier", &AInvisibleEntity::ms_oClass, APropAIBarrier::CreateTObject, APropAIBarrier::CreateTObjectInPlace,
                       APropAIBarrier::InitialiseClass, APropAIBarrier::DeinitialiseClass, 0x10000,
                       sizeof(APropAIBarrier), 16);

APropAIBarrier::APropAIBarrier()
{
    *m_pUnk70 |= 0x4000;
}

APropAIBarrier::~APropAIBarrier() {}

void APropAIBarrier::ProcessParams(const AEntityParams &a_rParams)
{
    ABaseEntity::ProcessParams(a_rParams);
    fn_7F0C8EF8(a_rParams, m_bBlockNPC, "BlockNPC");
    fn_7F0C8EF8(a_rParams, m_bBlockEnemies, "BlockEnemies");

    TINT iFlags = 0;
    if (m_bBlockNPC != TFALSE)
        iFlags = 1;
    if (m_bBlockEnemies != TFALSE)
        iFlags |= 2;

    GetCollisionObject()->m_uiUnk8C = iFlags;
}

void APropAIBarrier::HandleEntityIO(ABaseEntity *, const AEntityIOPacket &) {}

TFLOAT APropAIBarrier::UnkStripped() { return -1.0f; }
