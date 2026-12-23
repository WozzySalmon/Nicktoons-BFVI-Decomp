// Registers class ABob.
// Partly decompiled: some class layouts may still be placeholders of the right size.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"
#include "game/AModelFactory.h"

class APlayerEntity : public TObject {
public:
    APlayerEntity() __asm__("__13APlayerEntity");
    virtual ~APlayerEntity();
    static TClass ms_oClass;
};

class TUnkABobViewData {
public:
    TUINT8 m_aUnk00[0x04];
    TINT m_iUnk04;
    TINT m_iUnk08;
    TUINT8 m_aUnk0C[0x04];
    TFLOAT m_fUnk10;
    TFLOAT m_fUnk14;
    TFLOAT m_fUnk18;
    TFLOAT m_fUnk1C;
    TFLOAT m_fUnk20;
    TFLOAT m_fUnk24;
    TUINT8 m_aUnk28[0x58 - 0x28];
    TFLOAT m_fUnk58;
    TFLOAT m_fUnk5C;
    TFLOAT m_fUnk60;
    TFLOAT m_fUnk64;
    TUINT8 m_aUnk68[0x84 - 0x68];
    TFLOAT m_fUnk84;
    TUINT8 m_aUnk88[0x14];
    TINT m_iUnk9C;
    TINT m_iUnkA0;
};

class TUnkABobView {
public:
    TUINT8 m_aUnk00[0x14];
    TUnkABobViewData *m_pUnk14;
};

class TUnk7F0C4848 {
public:
    TBOOL Unk7F0BF3E0(TFLOAT a_fUnk) __asm__("fn_7F0BF3E0");

    TUINT8 m_aUnk00[0x48];
    TINT m_iUnk48;
    TFLOAT m_fUnk4C;
    TUINT8 m_aUnk50[0x280 - 0x50];
    TFLOAT m_fUnk280;
};

class AModelInstance {
public:
    void SetFlag(TBOOL a_bFlag)
    {
        if (a_bFlag)
            m_uiUnk5C |= 1;
        else
            m_uiUnk5C &= ~1;
    }

    TUINT8 m_aUnk00[0x5C];
    TUINT16 m_uiUnk5C;
};

extern TFLOAT lbl_80136BB0;
extern TFLOAT lbl_80136BA8;


class ABob;

class TUnk7F165BF8 {
public:
    TUnk7F165BF8(ABob *a_pOwner) __asm__("__16APlayerBehaviourP11ABaseEntity");
    TUINT8 m_aUnk[0x1110];
};

class TUnk7F10F4CC {
public:
    TUnk7F10F4CC(ABob *a_pOwner) __asm__("__15APlayerScheduleP11ABaseEntity");
    TUINT8 m_aUnk[0x70];
};

class ABob : public APlayerEntity {
    TDECLARE_CLASS();

public:
    ABob() __asm__("fn_7F11301C");
    virtual ~ABob();

    virtual void Unk7F113948(TFLOAT a_fUnk);
    virtual void Vfn_4() __asm__("fn_7F0C4788");
    virtual void Vfn_5() __asm__("fn_7F1130E0");
    virtual void Vfn_6() __asm__("PostCreate__13APlayerEntity");
    virtual void Vfn_7() __asm__("Destroy__11ABaseEntity");
    virtual void Unk7F1131F8();
    virtual void Vfn_9() __asm__("fn_7F0C23A4");
    virtual void Vfn_10() __asm__("fn_7F0C27FC");
    virtual void Vfn_11() __asm__("SetVisible__13APlayerEntityi");
    virtual void Vfn_12() __asm__("SetPosition__13APlayerEntityRC8TVector4");
    virtual void Vfn_13() __asm__("fn_7F0C2870");
    virtual void Vfn_14() __asm__("fn_7F0C289C");
    virtual void Vfn_15() __asm__("fn_7F0CC3F0");
    virtual void Vfn_16() __asm__("fn_7F0CC3F8");
    virtual void Vfn_17() __asm__("Unk7F0C4A00__11ACharEntity");
    virtual void Vfn_18() __asm__("fn_7F0CC400");
    virtual void Vfn_19() __asm__("fn_7F1137D0");
    virtual void Vfn_20() __asm__("fn_7F0C457C");
    virtual void Vfn_21() __asm__("OnTouched__11ABaseEntityPvN21");
    virtual void Vfn_22() __asm__("PreRenderUpdate__13APlayerEntity");
    virtual void Vfn_23() __asm__("Unk7F0C4A08__11ACharEntity");
    virtual void Vfn_24() __asm__("GetStepUpHeight__13APlayerEntity");
    virtual void Vfn_25() __asm__("HandleFallenThroughWorld__11ABaseEntity");
    virtual void Vfn_26() __asm__("fn_7F0C2284");
    virtual void Vfn_27() __asm__("fn_7F0C29C4");
    virtual void Vfn_28() __asm__("Unk7F0C2990__11ABaseEntity");
    virtual void Vfn_29() __asm__("Unk7F0C2998__11ABaseEntity");
    virtual void Vfn_30() __asm__("fn_7F0C29A0");
    virtual void Vfn_31() __asm__("Unk7F0C29AC__11ABaseEntity");
    virtual void Vfn_32() __asm__("Unk7F0C29B4__11ABaseEntity");
    virtual void Vfn_33() __asm__("fn_7F0C22DC");
    virtual void Vfn_34() __asm__("fn_7F113724");
    virtual void Vfn_35() __asm__("fn_7F1132A8");
    virtual void Vfn_36() __asm__("fn_7F0CC408");
    virtual TINT Unk7F114728();
    virtual void Vfn_38() __asm__("Unk7F0C49F0__11ACharEntity");
    virtual void Vfn_39() __asm__("Unk7F0C49F8__11ACharEntity");
    virtual TUnk7F0C4848 *Unk7F0C4848() __asm__("Unk7F0C4848__11ACharEntity");
    virtual void Vfn_41() __asm__("Unk7F0C4A1C__11ACharEntity");
    virtual void Vfn_42() __asm__("Unk7F0C4A28__11ACharEntity");
    virtual void Vfn_43() __asm__("Unk7F0C4A34__11ACharEntity");
    virtual void Vfn_44() __asm__("Unk7F0C4A40__11ACharEntity");
    virtual void Vfn_45() __asm__("StartStatesForTask__13APlayerEntityi");
    virtual void Vfn_46() __asm__("Unk7F0C4A4C__11ACharEntity");
    virtual void Vfn_47() __asm__("HandleTaskFailed__13APlayerEntityi");
    virtual void Vfn_48() __asm__("HandleTaskFinished__13APlayerEntityii");
    virtual void Vfn_49() __asm__("Unk7F0C4A54__11ACharEntity");
    virtual void Vfn_50() __asm__("Unk7F0C4A5C__11ACharEntity");
    virtual void Vfn_51() __asm__("fn_7F1144E4");
    virtual void Vfn_52() __asm__("OnRecoil__13APlayerEntityi");
    virtual void Unk7F113218();
    virtual void Unk7F113260();
    virtual void Vfn_55() __asm__("fn_7F0C2F78");
    virtual void Vfn_56() __asm__("fn_7F0C3440");
    virtual void Vfn_57() __asm__("CanHit__13APlayerEntityP11ABaseEntity");
    virtual void Vfn_58() __asm__("fn_7F0C3174");
    virtual void Vfn_59() __asm__("UpdateCurrentStateTask__13APlayerEntityf");
    virtual void Vfn_60() __asm__("fn_7F0C3EA4");
    virtual void Vfn_61() __asm__("GetDesiredFacing__13APlayerEntity");
    virtual void Vfn_62() __asm__("GetTurnSettings__13APlayerEntity");
    virtual void Vfn_63() __asm__("UpdateKnock__13APlayerEntityf");
    virtual void Vfn_64() __asm__("Unk7F0C4A88__11ACharEntity");
    virtual void Vfn_65() __asm__("AdjustAttackMessage__13APlayerEntityP11ABaseEntityPv");
    virtual void Vfn_66() __asm__("InitIdleState__13APlayerEntity");
    virtual void Vfn_67() __asm__("Unk7F0C4A9C__11ACharEntity");
    virtual void Vfn_68() __asm__("Unk7F0C4AA4__11ACharEntity");
    virtual void Vfn_69() __asm__("Unk7F0C4AA8__11ACharEntity");
    virtual void Vfn_70() __asm__("InitMoveState__13APlayerEntity");
    virtual void Vfn_71() __asm__("UpdateMoveState__13APlayerEntityf");
    virtual void Vfn_72() __asm__("InitAttackState__13APlayerEntity");
    virtual void Vfn_73() __asm__("UpdateAttackState__13APlayerEntityf");
    virtual void Vfn_74() __asm__("fn_7F0C3380");
    virtual void Vfn_75() __asm__("fn_7F0C33BC");
    virtual void Unk7F1147A8();
    virtual TBOOL Unk7F1147CC();
    virtual void Vfn_78() __asm__("Unk7F0C4AD4__11ACharEntity");
    virtual void Vfn_79() __asm__("Unk7F0C4AD8__11ACharEntity");
    virtual TBOOL Unk7F114A08();
    virtual void Vfn_81() __asm__("SetPlayer__13APlayerEntityP17TUnk7F10E30CEntryi");
    virtual void Vfn_82() __asm__("IsTrapped__13APlayerEntity");
    virtual void Vfn_83() __asm__("IsStruggling__13APlayerEntity");
    virtual void Vfn_84() __asm__("Teleport__13APlayerEntityRC8TVector4");
    virtual TBOOL Unk7F1146A8();
    virtual TBOOL Unk7F114688();
    virtual void Vfn_87() __asm__("SetInDeathZone__13APlayerEntityi");
    virtual void Vfn_88() __asm__("Restart__13APlayerEntity");
    virtual void Vfn_89() __asm__("fn_7F113A70");
    virtual void Vfn_90() __asm__("GetNumSpecials__13APlayerEntity");
    virtual TFLOAT Unk7F1146C8();
    virtual TINT Unk7F114678();
    virtual void Vfn_93() __asm__("Unk93__13APlayerEntity");
    virtual TBOOL Unk7F1147EC(TINT a_iValue);
    virtual TINT *Unk7F114660();
    virtual TFLOAT Unk7F1146D8();
    virtual TFLOAT Unk7F114718();
    virtual TFLOAT Unk7F1146E8();
    virtual TFLOAT Unk7F1146F8();
    virtual TFLOAT Unk7F114708();
    virtual TINT *Unk7F11466C();
    virtual void Vfn_102() __asm__("Unk102__13APlayerEntity");
    virtual TBOOL Unk7F114A10();
    virtual TINT Unk7F1142E8();
    virtual TFLOAT Unk7F114374();
    virtual TINT Unk7F1143A4();
    virtual TINT Unk7F1143F0(TINT a_iValue);
    virtual TINT Unk7F114738();
    virtual TINT Unk7F114740(TINT a_iMode);
    virtual TBOOL Unk7F114794(TINT a_iValue);
    virtual void Vfn_111() __asm__("UpdateMovement__13APlayerEntityf");
    virtual void Vfn_112() __asm__("UpdateCatapult__13APlayerEntityf");
    virtual void Vfn_113() __asm__("UpdateClimbing__13APlayerEntityf");
    virtual void Vfn_114() __asm__("UpdateJumping__13APlayerEntityf");
    virtual void Vfn_115() __asm__("Unk115__13APlayerEntityf");
    virtual void Vfn_116() __asm__("fn_7F113BB8");
    virtual void Vfn_117() __asm__("UpdateUse__13APlayerEntityf");
    virtual void Vfn_118() __asm__("UpdateSwap__13APlayerEntityf");
    virtual void Vfn_119() __asm__("UpdateDeath__13APlayerEntityf");
    virtual void Vfn_120() __asm__("Unk120__13APlayerEntityf");
    virtual void Vfn_121() __asm__("UpdateFidget__13APlayerEntityf");
    virtual void Vfn_122() __asm__("UpdatePound__13APlayerEntityf");
    virtual void Vfn_123() __asm__("UpdateFloating__13APlayerEntityf");
    virtual void Vfn_124() __asm__("UpdateShell__13APlayerEntityf");
    virtual void Vfn_125() __asm__("GetMoveState__13APlayerEntity");
    virtual void Vfn_126() __asm__("IsMoveState__13APlayerEntityi");
    virtual void Vfn_127() __asm__("IsAttackState__13APlayerEntityi");
    virtual TBOOL Unk7F114384();
    virtual TBOOL Unk7F11441C(TINT a_iValue);
    virtual void Vfn_130() __asm__("IsJumpState__13APlayerEntityi");
    virtual void Vfn_131() __asm__("IsPoundState__13APlayerEntityi");
    virtual void Vfn_132() __asm__("FindTarget__13APlayerEntityfff");
    virtual void Vfn_133() __asm__("GetAttackDirection__13APlayerEntity");
    virtual void Vfn_134() __asm__("GetAimDirection__13APlayerEntity");
    virtual void Vfn_135() __asm__("FindUsable__13APlayerEntity");
    virtual void Vfn_136() __asm__("Attack__13APlayerEntityfiifffii");
    virtual void Vfn_137() __asm__("FindOtherCharacter__13APlayerEntity");
    virtual TBOOL Vfn_138() __asm__("fn_7F114494");
    virtual void Vfn_139() __asm__("CanJump__13APlayerEntity");
    virtual void Vfn_140() __asm__("CanBounce__13APlayerEntity");
    virtual TBOOL Unk7F113B48(TINT a_iValue);
    virtual void Vfn_142() __asm__("CanDoubleJump__13APlayerEntity");
    virtual void Vfn_143() __asm__("CanAttack__13APlayerEntity");
    virtual void Vfn_144() __asm__("CanUseSpecial__13APlayerEntity");
    virtual TBOOL Unk7F114454(TINT a_iValue);
    virtual void Vfn_146() __asm__("CanGoOnAttacking__13APlayerEntity");
    virtual TBOOL Unk7F114438(TINT a_iValue);
    virtual void Vfn_148() __asm__("CanUse__13APlayerEntity");
    virtual TBOOL Unk7F113B80(TINT a_iValue);
    virtual void Vfn_150() __asm__("CanSwap__13APlayerEntity");
    virtual TBOOL Unk7F113B64(TINT a_iValue);
    virtual void Vfn_152() __asm__("CanClimb__13APlayerEntity");
    virtual TBOOL Unk7F113B9C(TINT a_iValue);
    virtual void Vfn_154() __asm__("CanPound__13APlayerEntity");
    virtual void Vfn_155() __asm__("InitCowerState__13APlayerEntity");
    virtual void Vfn_156() __asm__("UpdateCowerState__13APlayerEntity");
    virtual void Vfn_157() __asm__("IsFloatState__13APlayerEntityi");
    virtual void Vfn_158() __asm__("ResetMotor__13APlayerEntityi");

    void Unk7F113ED4(TBOOL a_bFlag);
    void Unk7F0FF3DC() __asm__("OnDataLoad__13APlayerEntity");
    void Unk7F0C2090(TINT a_iState) __asm__("fn_7F0C2090");
    TBOOL Unk7F0C471C() __asm__("fn_7F0C471C");
    void Unk7F11398C(TFLOAT a_fUnk) __asm__("fn_7F11398C");
    void Unk7F101590(TFLOAT a_fUnk) __asm__("Tick__13APlayerEntityf");
    TBOOL Unk7F1007B8(TINT a_iValue) __asm__("CanBeHit__13APlayerEntityi");
    TBOOL Unk7F105FBC() __asm__("CanMove__13APlayerEntity");
    TBOOL Unk7F10A0DC(TFLOAT a_f1, TFLOAT a_f2, TFLOAT a_f3, TFLOAT a_f4) __asm__("HasBlownUpEnemy__13APlayerEntityffff");

    TUINT8 m_aUnk04[0x0C - 0x04];
    TINT16 m_iUnk0C;
    TUINT8 m_aUnk0E[0x6A];
    TUnkABobView *m_pUnk78;
    TUINT8 m_aUnk7C[0x15C - 0x7C];
    TUnk7F165BF8 *m_pUnk15C;
    TUnk7F10F4CC *m_pUnk160;
    TUINT8 m_aUnk164[0x1C4 - 0x164];
    TINT8 m_iUnk1C4;
    TUINT8 m_aUnk1C5[0x4E0 - 0x1C5];
    TINT m_iUnk4E0;
    TINT m_iUnk4E4;
    TINT m_iUnk4E8;
    AModelInstance *m_pUnk4EC;
    AModelInstance *m_pUnk4F0;
    TINT m_iUnk4F4;
    TFLOAT m_fUnk4F8;
    TUINT8 m_aUnk4FC[0x500 - 0x4FC];
};

TClass *ABob::GetClass() const { return &ms_oClass; }
TObject *ABob::CreateTObject() { return (TObject *)new ABob(); }
TObject *ABob::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ABob(); }
void ABob::InitialiseClass() {}
void ABob::DeinitialiseClass() {}
TClass ABob::ms_oClass("ABob", &APlayerEntity::ms_oClass, ABob::CreateTObject, ABob::CreateTObjectInPlace,
                       ABob::InitialiseClass, ABob::DeinitialiseClass, 0x0,
                       sizeof(ABob), 16);

extern TINT lbl_800634CC[];
extern TINT lbl_800635B0[];

TBOOL ABob::Unk7F113B48(TINT a_iValue)
{
    switch (a_iValue) {
    case 0x2f:
    case 0x30:
        return TTRUE;
    default:
        return TFALSE;
    }
}
TBOOL ABob::Unk7F113B64(TINT a_iValue)
{
    switch (a_iValue) {
    case 0x2f:
    case 0x30:
        return TTRUE;
    default:
        return TFALSE;
    }
}
TBOOL ABob::Unk7F113B80(TINT a_iValue)
{
    switch (a_iValue) {
    case 0x2f:
    case 0x30:
        return TTRUE;
    default:
        return TFALSE;
    }
}
TBOOL ABob::Unk7F113B9C(TINT a_iValue)
{
    switch (a_iValue) {
    case 0x2f:
    case 0x30:
        return TTRUE;
    default:
        return TFALSE;
    }
}
TFLOAT ABob::Unk7F114374() { return m_pUnk78->m_pUnk14->m_fUnk84; }
TBOOL ABob::Unk7F11441C(TINT a_iValue)
{
    switch (a_iValue) {
    case 0x27:
    case 0x28:
    case 0x29:
    case 0x2a:
    case 0x2b:
    case 0x2c:
    case 0x2d:
    case 0x2e:
        return TTRUE;
    default:
        return TFALSE;
    }
}
TINT *ABob::Unk7F114660() { return lbl_800634CC; }
TINT *ABob::Unk7F11466C() { return lbl_800635B0; }
TINT ABob::Unk7F114678() { return m_pUnk78->m_pUnk14->m_iUnk08; }
TFLOAT ABob::Unk7F1146C8() { return m_pUnk78->m_pUnk14->m_fUnk10; }
TFLOAT ABob::Unk7F1146D8() { return m_pUnk78->m_pUnk14->m_fUnk14; }
TFLOAT ABob::Unk7F1146E8() { return m_pUnk78->m_pUnk14->m_fUnk1C; }
TFLOAT ABob::Unk7F1146F8() { return m_pUnk78->m_pUnk14->m_fUnk20; }
TFLOAT ABob::Unk7F114708() { return m_pUnk78->m_pUnk14->m_fUnk24; }
TFLOAT ABob::Unk7F114718() { return m_pUnk78->m_pUnk14->m_fUnk18; }
TINT ABob::Unk7F114728() { return m_pUnk78->m_pUnk14->m_iUnk04; }
TINT ABob::Unk7F114738() { return 4; }
TBOOL ABob::Unk7F114794(TINT a_iValue) { return a_iValue >= 0x53 && a_iValue <= 0x56; }
TBOOL ABob::Unk7F114A08() { return TFALSE; }
TBOOL ABob::Unk7F114A10() { return TTRUE; }

void ABob::Unk7F1131F8()
{
    Unk7F0FF3DC();
}

void ABob::Unk7F113948(TFLOAT a_fUnk)
{
    Unk7F11398C(a_fUnk);
    Unk7F101590(a_fUnk);
}

TBOOL ABob::Unk7F114384()
{
    switch (m_iUnk0C) {
    case 0x31:
    case 0x32:
    case 0x33:
    case 0x34:
    case 0x35:
    case 0x36:
    case 0x37:
    case 0x38:
    case 0x39:
        return TTRUE;
    default:
        return TFALSE;
    }
}

TINT ABob::Unk7F1143F0(TINT a_iValue)
{
    if (m_iUnk1C4 > 3)
        return 0x2d;
    switch (a_iValue) {
    case 0x27:
        return 0x2a;
    default:
        return 0x27;
    }
}

TBOOL ABob::Unk7F114438(TINT a_iValue)
{
    TBOOL bResult = TFALSE;
    if (a_iValue == 0x29 || a_iValue == 0x2c)
        bResult = TTRUE;
    return bResult;
}

TBOOL ABob::Unk7F114454(TINT a_iValue)
{
    switch (a_iValue) {
    case 0x2f:
    case 0x30:
    case 0x33:
    case 0x36:
    case 0x39:
        return TTRUE;
    default:
        return TFALSE;
    }
}

TBOOL ABob::Unk7F114688()
{
    return m_pUnk78->m_pUnk14->m_iUnk9C != 0;
}

TBOOL ABob::Unk7F1146A8()
{
    return m_pUnk78->m_pUnk14->m_iUnkA0 != 0;
}

void ABob::Unk7F1147A8()
{
    Unk7F0C2090(0x5a);
}

TBOOL ABob::Unk7F1147CC()
{
    return Unk7F0C471C();
}

ABob::ABob()
    : m_iUnk4E0(-1)
    , m_iUnk4E4(-1)
    , m_iUnk4E8(-1)
    , m_pUnk4EC(TNULL)
    , m_pUnk4F0(TNULL)
    , m_iUnk4F4(0)
    , m_fUnk4F8(-1.0f)
{
}

ABob::~ABob()
{
    AModelFactory::ms_pSingleton->DestroyInstance(m_pUnk4EC);
    AModelFactory::ms_pSingleton->DestroyInstance(m_pUnk4F0);
}

void ABob::Unk7F113218()
{
    m_pUnk15C = new TUnk7F165BF8(this);
}

void ABob::Unk7F113260()
{
    m_pUnk160 = new TUnk7F10F4CC(this);
}

void ABob::Unk7F113ED4(TBOOL a_bFlag)
{
    m_pUnk4F0->SetFlag(a_bFlag);
    m_pUnk4EC->SetFlag(a_bFlag);
}

TINT ABob::Unk7F1142E8()
{
    if (Unk7F0C4848()->Unk7F0BF3E0(lbl_80136BB0) == TTRUE)
    {
        if (Unk7F0C4848()->m_fUnk280 <= lbl_80136BA8)
            return 0x31;
        return 0x34;
    }
    return 0x37;
}

TINT ABob::Unk7F1143A4()
{
    if (Unk7F10A0DC(m_pUnk78->m_pUnk14->m_fUnk58,
                    m_pUnk78->m_pUnk14->m_fUnk5C,
                    m_pUnk78->m_pUnk14->m_fUnk64,
                    m_pUnk78->m_pUnk14->m_fUnk60 * 2.0f) == TTRUE)
        return 0x2d;
    return 0x27;
}

TINT ABob::Unk7F114740(TINT a_iMode)
{
    switch (a_iMode) {
    case 0:
        return 0x53;
    case 1:
        return 0x54;
    case 2:
        return 0x55;
    case 3:
        return 0x56;
    default:
        return -1;
    }
}

TBOOL ABob::Unk7F1147EC(TINT a_iValue)
{
    TBOOL bResult = TFALSE;
    if (a_iValue != 5 && Unk7F1007B8(a_iValue) != 0)
        bResult = TTRUE;
    return bResult;
}
