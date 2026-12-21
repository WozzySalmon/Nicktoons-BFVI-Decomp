// Stub written by tools/gen_class_stubs.py: only the registration of
// class AProjectileVortexOozeBall: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"
#include "toshi/TVector4.h"

extern const TVector4 lbl_800CFFF0 __asm__("_8TVector4.VEC_ZERO");

extern class TUnk7F0C4B38 *lbl_80135530 __asm__("lbl_80135530");

class ACollisionObject;

class AVortexMonster : public TObject {
public:
    void Unk7F0F1120(const TVector4 &a_rVec) __asm__("fn_7F0F1120");
};

class ABaseEntity : public TObject {
public:
    virtual void Unk4() __asm__("fn_7F0C210C");
    virtual void OnLODChanging(TINT a_iLOD) __asm__("OnLODChanging__11ABaseEntityi");
    virtual void Unk6() __asm__("fn_7F0C211C");
    virtual void PostCreate() __asm__("PostCreate__11ABaseEntity");
    virtual void Destroy() __asm__("Destroy__11ABaseEntity");
    virtual void OnDataLoad() __asm__("OnDataLoad__11ABaseEntity");
    virtual void ProcessParams(const void *a_rParams) __asm__("fn_7F0C23A4");
    virtual void Unk11() __asm__("fn_7F0C27FC");
    virtual void Unk12() __asm__("fn_7F0C2808");
    virtual void Unk13() __asm__("fn_7F0C2838");
    virtual void Unk14() __asm__("fn_7F0C2870");
    virtual void Unk15() __asm__("fn_7F0C289C");
    virtual void *GetModelComponent() __asm__("GetModelComponent__11ABaseEntity");
    virtual void Unk17() __asm__("Unk7F0C2920__11ABaseEntity");
    virtual void Unk18() __asm__("Unk7F0C2928__11ABaseEntity");
    virtual void Unk19() __asm__("Unk7F0C2930__11ABaseEntity");
    virtual void HandleEntityIO(ABaseEntity *a_pCaller, const void *a_rPacket) __asm__("HandleEntityIO__11ABaseEntityP11ABaseEntityRC15AEntityIOPacket");
    virtual void Unk21() __asm__("fn_7F0C293C");
    virtual void OnTouched(void *a_pUnk1, void *a_pUnk2, void *a_pUnk3) __asm__("OnTouched__11ABaseEntityPvN21");
    virtual void PreRenderUpdate() __asm__("PreRenderUpdate__11ABaseEntity");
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
    virtual void OnLeaveState(TINT a_iState) __asm__("OnLeaveState__11ABaseEntityi");
    virtual void OnEnterState(TINT a_iState) __asm__("OnEnterState__11ABaseEntityi");

    TUINT8 m_aUnk04[8];
    TINT16 m_iUnk0C;
    TUINT8 m_aUnk0E[0x62];
    TUINT32 *m_pUnk70;
};

class TUnk7F15BB6CData {
public:
    TUINT8 m_aUnk[0x68];
    TINT m_iUnk68;
    TINT m_iUnk6C;
};

class APlayerEntity : public ABaseEntity {
public:
    static TClass ms_oClass;

    virtual void UnkSlot36();
    virtual void UnkSlot37();
    virtual void UnkSlot38();
    virtual void UnkSlot39();
    virtual void UnkSlot40();
    virtual void UnkSlot41();
    virtual void UnkSlot42();
    virtual void UnkSlot43();
    virtual void UnkSlot44();
    virtual void UnkSlot45();
    virtual void UnkSlot46();
    virtual void UnkSlot47();
    virtual void UnkSlot48();
    virtual void UnkSlot49();
    virtual void UnkSlot50();
    virtual void UnkSlot51();
    virtual void UnkSlot52();
    virtual void UnkSlot53();
    virtual void UnkSlot54();
    virtual void UnkSlot55();
    virtual void UnkSlot56();
    virtual void UnkSlot57();
    virtual void UnkSlot58();
    virtual void UnkSlot59();
    virtual void UnkSlot60();
    virtual void UnkSlot61();
    virtual void UnkSlot62();
    virtual void UnkSlot63();
    virtual void UnkSlot64();
    virtual void UnkSlot65();
    virtual void UnkSlot66();
    virtual void UnkSlot67();
    virtual void UnkSlot68();
    virtual void UnkSlot69();
    virtual void UnkSlot70();
    virtual void UnkSlot71();
    virtual void UnkSlot72();
    virtual void UnkSlot73();
    virtual void UnkSlot74();
    virtual void UnkSlot75();
    virtual void UnkSlot76();
    virtual void UnkSlot77();
    virtual void UnkSlot78();
    virtual void UnkSlot79();
    virtual void UnkSlot80();
    virtual void UnkSlot81();
    virtual void UnkSlot82();
    virtual void UnkSlot83();
    virtual void UnkSlot84();
    virtual void UnkSlot85();
    virtual void UnkSlot86();
    virtual void UnkSlot87();
    virtual void UnkSlot88();
    virtual void UnkSlot89();
    virtual void UnkSlot90();
    virtual void UnkSlot91();
    virtual void UnkSlot92();
    virtual void UnkSlot93();
    virtual void UnkSlot94();
    virtual TUnk7F15BB6CData *UnkSlot95();

    TUINT8 m_aUnk74[0x144];
    TObject *m_pUnk1B8;
};

class APropCatapult : public ABaseEntity {
public:
    static TClass ms_oClass;

    virtual void UnkSlot36();
    virtual void UnkSlot37();
    virtual void UnkSlot38();
    virtual void UnkSlot39();
};

class TUnk7F0C4B38Result {
public:
    ABaseEntity *m_pEntity;
    TFLOAT m_fUnk04;
};

class TUnk7F0C4B38 {
public:
    TUnk7F0C4B38Result *Unk7F0C6D70(const TVector4 *a_pPos, TUINT32 *a_pCount,
                                   TFLOAT a_fRadius, void *a_pCallback,
                                   TINT a_iUnk, TINT a_iMax, TINT a_iUnk2,
                                   TINT a_iUnk3) __asm__("fn_7F0C6D70");
};

inline TUnk7F0C4B38Result &TUnk7F0C4B38ResultAt(TUnk7F0C4B38Result *a_pResults, TUINT32 a_uiIndex)
{
    return *(TUnk7F0C4B38Result *)(a_uiIndex * sizeof(TUnk7F0C4B38Result) + (TUINT)a_pResults);
}

class TUnk7F15C758 {
public:
    TUnk7F15C758(void *a_pOwner, TFLOAT a_fValue, TINT a_iUnk1, TINT a_iUnk2) __asm__("fn_7F15C758");

    TUINT8 m_aUnk00[0x10];
    TFLOAT m_fUnk10;
};

class AGenericProjectile : public TObject {
public:
    virtual ~AGenericProjectile();
    virtual void Unk7F15CD84() __asm__("fn_7F15CD84");
    virtual void Unk7F15CF50() __asm__("fn_7F15CF50");
    virtual void Unk7F15D2D4(TINT a_iUnk) __asm__("fn_7F15D2D4");
    virtual void Unk7F15DC34() __asm__("Unk7F15DC34__18AGenericProjectileP18TUnk7F15C448Result");
    virtual void Unk7F15DC38() __asm__("Unk7F15DC38__18AGenericProjectileP18TUnk7F15C448Result");
    virtual void Unk7F15DC3C() __asm__("Unk7F15DC3C__18AGenericProjectileP18TUnk7F15C448Result");
    virtual void Unk7F15DC40() __asm__("Unk7F15DC40__18AGenericProjectileP18TUnk7F15C448Result");
    virtual void Unk7F15D5C0() __asm__("fn_7F15D5C0");
    AGenericProjectile(TINT a_iType, TUnk7F15C758 *a_pHelper) __asm__("fn_7F15CB5C");
    void Unk7F15D4B8(void *a_pActor) __asm__("fn_7F15D4B8");
    static TClass ms_oClass;

    TUINT8 m_aUnk04[4];
    AVortexMonster *m_pUnk08;
    TUINT8 m_aUnk0C[0x14];
    TVector4 m_vUnk20;
    TUINT8 m_aUnk30[0x20];
    TUnk7F15C758 *m_pUnk50;
    TUINT8 m_aUnk54[0x28c];
};

class AProjectileVortexOozeBall : public AGenericProjectile {
    TDECLARE_CLASS();

public:
    virtual ~AProjectileVortexOozeBall();
    virtual void Unk7F15DC34() __asm__("fn_7F15BCB8");
    virtual void Unk7F15DC3C() __asm__("fn_7F15BE88");
    AProjectileVortexOozeBall() __asm__("fn_7F15BBDC");
    void Unk7F15BCAC(TFLOAT a_fValue);

    TVector4 m_vUnk2E0;
};

TClass *AProjectileVortexOozeBall::GetClass() const { return &ms_oClass; }
TObject *AProjectileVortexOozeBall::CreateTObject() { return (TObject *)new AProjectileVortexOozeBall(); }
TObject *AProjectileVortexOozeBall::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AProjectileVortexOozeBall(); }
void AProjectileVortexOozeBall::InitialiseClass() {}
void AProjectileVortexOozeBall::DeinitialiseClass() {}
TClass AProjectileVortexOozeBall::ms_oClass("AProjectileVortexOozeBall", &AGenericProjectile::ms_oClass, AProjectileVortexOozeBall::CreateTObject, AProjectileVortexOozeBall::CreateTObjectInPlace,
                       AProjectileVortexOozeBall::InitialiseClass, AProjectileVortexOozeBall::DeinitialiseClass, 0x10000,
                       sizeof(AProjectileVortexOozeBall), 16);

AProjectileVortexOozeBall::AProjectileVortexOozeBall()
    : AGenericProjectile(0x15, new TUnk7F15C758(this, 0.5f, -0x93, 0)),
      m_vUnk2E0(lbl_800CFFF0)
{
}

AProjectileVortexOozeBall::~AProjectileVortexOozeBall() {}

void AProjectileVortexOozeBall::Unk7F15BCAC(TFLOAT a_fValue)
{
    m_pUnk50->m_fUnk10 = a_fValue;
}

void AProjectileVortexOozeBall::Unk7F15DC34()
{
    TVector4 vUnk = m_vUnk2E0;
    m_pUnk08->Unk7F0F1120(vUnk);

    TUINT32 uiCount;
    TUnk7F0C4B38Result *pResults = lbl_80135530->Unk7F0C6D70(
        &m_vUnk20, &uiCount, 1.5f, TNULL, 1, 0x1f4, 0, 1);

    for (TUINT32 i = 0; i < uiCount; i++) {
        ABaseEntity *pEntity = TUnk7F0C4B38ResultAt(pResults, i).m_pEntity;
        if (pEntity->GetCollisionObject() == TNULL)
            continue;
        TUINT32 uiFlags = *pEntity->m_pUnk70;
        if ((uiFlags & 0x10) == 0) {
            if ((uiFlags & 0x8) == 0)
                continue;
        }
        TClass *pPlayerClass = &APlayerEntity::ms_oClass;
        if (pEntity->GetClass()->IsA(pPlayerClass)) {
            APlayerEntity *pPlayer = (APlayerEntity *)pEntity;
            TUnk7F15BB6CData *pData = pPlayer->UnkSlot95();
            TBOOL bUnk = pData->m_iUnk68 == pPlayer->m_iUnk0C || pData->m_iUnk6C == pPlayer->m_iUnk0C;
            if (bUnk) {
                TObject *pProp = pPlayer->m_pUnk1B8;
                TClass *pCatapultClass = &APropCatapult::ms_oClass;
                if (pProp->GetClass()->IsA(pCatapultClass))
                    ((APropCatapult *)pProp)->UnkSlot39();
            }
        }
        Unk7F15D4B8(pEntity);
    }

    Unk7F15D2D4(1);
}

void AProjectileVortexOozeBall::Unk7F15DC3C()
{
    TUINT32 uiCount;
    TUnk7F0C4B38Result *pResults = lbl_80135530->Unk7F0C6D70(
        &m_vUnk20, &uiCount, 1.5f, TNULL, 1, 0x1f4, 0, 1);

    for (TUINT32 i = 0; i < uiCount; i++) {
        ABaseEntity *pEntity = TUnk7F0C4B38ResultAt(pResults, i).m_pEntity;
        if (pEntity->GetCollisionObject() == TNULL)
            continue;
        TUINT32 uiFlags = *pEntity->m_pUnk70;
        if ((uiFlags & 0x10) == 0) {
            if ((uiFlags & 0x8) == 0)
                continue;
        }
        TClass *pPlayerClass = &APlayerEntity::ms_oClass;
        if (pEntity->GetClass()->IsA(pPlayerClass)) {
            APlayerEntity *pPlayer = (APlayerEntity *)pEntity;
            TUnk7F15BB6CData *pData = pPlayer->UnkSlot95();
            TBOOL bUnk = pData->m_iUnk68 == pPlayer->m_iUnk0C || pData->m_iUnk6C == pPlayer->m_iUnk0C;
            if (bUnk) {
                TObject *pProp = pPlayer->m_pUnk1B8;
                TClass *pCatapultClass = &APropCatapult::ms_oClass;
                if (pProp->GetClass()->IsA(pCatapultClass))
                    ((APropCatapult *)pProp)->UnkSlot39();
            }
        }
        Unk7F15D4B8(pEntity);
    }

    Unk7F15D2D4(1);
}
