// Unit 0x7F0FEF50-0x7F10C694: APlayerEntity.
#include <new>
#include "toshi/TObject.h"
#include "toshi/TVector4.h"
#include "toshi/TMatrix44.h"

class APropClimbable {
public:
    static TClass ms_oClass;
};

class TUnk80135580 {
public:
    TUINT8 m_aUnk00[0x14];
    TFLOAT m_fUnk14;
    TUINT8 m_aUnk18[0x0C];
    TFLOAT m_fUnk24;
    TUINT8 m_aUnk28[0x30];
    TFLOAT m_fUnk58;
    TUINT8 m_aUnk5C[0x124 - 0x5C];
    TFLOAT m_fUnk124;
    TFLOAT m_fUnk128;
    TFLOAT m_fUnk12C;
    TFLOAT m_fUnk130;
    TFLOAT m_fUnk134;
};

static TUnk80135580 *ms_pUnk80135580 __asm__("lbl_80135580");

struct TUnk7F0933C8 {
    TINT m_iUnk00;
    TUINT8 m_aUnk04[0xCC];

    TBOOL IsActive() const { return m_iUnk00 & 1; }
    void Unk7F093670(const TMatrix44 &a_rcMatrix) __asm__("fn_7F093670");
    void Unk7F093A6C() __asm__("fn_7F093A6C");
};

struct TUnkSlot96 {
    TINT m_iUnk00;
    TUINT8 m_aUnk04[0x44 - 4];
    TINT m_iUnk44;
    TINT m_iUnk48;
    TINT m_iUnk4C;
};

struct TUnk1B0 {
    TUINT8 m_aUnk00[0x1C];
    TFLOAT m_fUnk1C;
};

struct TUnk4A00 {
    TUINT8 m_aUnk00[0x28];
    TFLOAT m_fUnk28;
};

struct TUnkModel {
    TUINT8 m_aUnk00[0x44];
    TFLOAT m_fUnk44;
    void Unk7F0C1170(const TVector4 &a_rcVec) __asm__("fn_7F0C1170");
};

class ACharEntity : public TObject {
public:
    static TClass ms_oClass;

    TUINT8 m_aUnk04[0x08];
    TINT16 m_iUnk0C;
    TUINT8 m_aUnk0E[0x02];
    TMatrix44 m_mUnk10;
    TUINT8 m_aUnk50[0x120 - 0x50];
    TINT m_iUnk120;
    TUINT8 m_aUnk124[0x10];
    TINT m_iUnk134;
    TUINT8 m_aUnk138[0x08];
    TVector4 m_vUnk140;
    TUINT8 m_aUnk150[0x20];
};

class APlayerEntity : public ACharEntity {
    TDECLARE_CLASS();

public:
    virtual ~APlayerEntity();
    virtual void Vfn4() __asm__("fn_7F101590");
    virtual void Vfn5() __asm__("fn_7F0C4788");
    virtual void Vfn6() __asm__("fn_7F0FF594");
    virtual void Vfn7() __asm__("fn_7F0FF464");
    virtual void Vfn8() __asm__("Destroy__11ABaseEntity");
    virtual void VfnUnk7F0FF3DC() __asm__("fn_7F0FF3DC");
    virtual void Vfn10() __asm__("fn_7F0C23A4");
    virtual void Vfn11() __asm__("fn_7F0C27FC");
    virtual void Vfn12() __asm__("fn_7F10A088");
    virtual void Vfn13() __asm__("fn_7F1080C8");
    virtual void Vfn14() __asm__("fn_7F0C2870");
    virtual void Vfn15() __asm__("fn_7F0C289C");
    virtual void Vfn16() __asm__("fn_7F0CC3F0");
    virtual void Vfn17() __asm__("fn_7F0CC3F8");
    virtual TUnk4A00 *Vfn18() __asm__("Unk7F0C4A00__11ACharEntity");
    virtual void Vfn19() __asm__("fn_7F0CC400");
    virtual void Vfn20() __asm__("fn_7F0FFA80");
    virtual void Vfn21() __asm__("fn_7F0C457C");
    virtual void Vfn22() __asm__("OnTouched__11ABaseEntityPvN21");
    virtual void Vfn23() __asm__("fn_7F101A4C");
    virtual void Vfn24() __asm__("Unk7F0C4A08__11ACharEntity");
    virtual TFLOAT Unk7F10C1AC();
    virtual void Vfn26() __asm__("Unk7F0C2988__11ABaseEntity");
    virtual void Vfn27() __asm__("fn_7F0C2284");
    virtual void Vfn28() __asm__("fn_7F0C29C4");
    virtual void Vfn29() __asm__("Unk7F0C2990__11ABaseEntity");
    virtual void Vfn30() __asm__("Unk7F0C2998__11ABaseEntity");
    virtual void Vfn31() __asm__("fn_7F0C29A0");
    virtual void Vfn32() __asm__("Unk7F0C29AC__11ABaseEntity");
    virtual void Vfn33() __asm__("Unk7F0C29B4__11ABaseEntity");
    virtual void Vfn34() __asm__("fn_7F0C22DC");
    virtual void Vfn35() __asm__("fn_7F101138");
    virtual void Vfn36() __asm__("fn_7F10091C");
    virtual void Vfn37() __asm__("fn_7F0CC408");
    virtual void Pure38() = 0;
    virtual void Vfn39() __asm__("Unk7F0C49F0__11ACharEntity");
    virtual void Vfn40() __asm__("Unk7F0C49F8__11ACharEntity");
    virtual TUnkModel *Vfn41() __asm__("Unk7F0C4848__11ACharEntity");
    virtual void Vfn42() __asm__("Unk7F0C4A1C__11ACharEntity");
    virtual void Vfn43() __asm__("Unk7F0C4A28__11ACharEntity");
    virtual void Vfn44() __asm__("Unk7F0C4A34__11ACharEntity");
    virtual void Vfn45() __asm__("Unk7F0C4A40__11ACharEntity");
    virtual void Vfn46() __asm__("fn_7F1085C4");
    virtual void Vfn47() __asm__("Unk7F0C4A4C__11ACharEntity");
    virtual void Vfn48() __asm__("fn_7F108A30");
    virtual void Vfn49() __asm__("fn_7F108B2C");
    virtual void Vfn50() __asm__("Unk7F0C4A54__11ACharEntity");
    virtual void Vfn51() __asm__("Unk7F0C4A5C__11ACharEntity");
    virtual void Vfn52() __asm__("fn_7F1078A0");
    virtual void Vfn53() __asm__("fn_7F107AE4");
    virtual void Pure54() = 0;
    virtual void Pure55() = 0;
    virtual void Vfn56() __asm__("fn_7F0C2F78");
    virtual void Vfn57() __asm__("fn_7F0C3440");
    virtual void Vfn58() __asm__("fn_7F1073D8");
    virtual void Vfn59() __asm__("fn_7F0C3174");
    virtual void Vfn60() __asm__("fn_7F108944");
    virtual void Vfn61() __asm__("fn_7F0C3EA4");
    virtual void Vfn62() __asm__("fn_7F1055E8");
    virtual void Vfn63() __asm__("fn_7F0FF6D8");
    virtual void Vfn64() __asm__("fn_7F107BD4");
    virtual void Vfn65() __asm__("Unk7F0C4A88__11ACharEntity");
    virtual void Vfn66() __asm__("fn_7F10BB74");
    virtual void Vfn67() __asm__("fn_7F108C8C");
    virtual void Vfn68() __asm__("Unk7F0C4A9C__11ACharEntity");
    virtual void Vfn69() __asm__("Unk7F0C4AA4__11ACharEntity");
    virtual void Vfn70() __asm__("Unk7F0C4AA8__11ACharEntity");
    virtual void Vfn71() __asm__("fn_7F108D14");
    virtual void Vfn72() __asm__("fn_7F108FA4");
    virtual void Vfn73() __asm__("fn_7F109114");
    virtual void Vfn74() __asm__("fn_7F1091BC");
    virtual void Vfn75() __asm__("fn_7F0C3380");
    virtual void Vfn76() __asm__("fn_7F0C33BC");
    virtual void Vfn77() __asm__("Unk7F0C4AC8__11ACharEntity");
    virtual void Vfn78() __asm__("Unk7F0C4ACC__11ACharEntity");
    virtual void Vfn79() __asm__("Unk7F0C4AD4__11ACharEntity");
    virtual void Vfn80() __asm__("Unk7F0C4AD8__11ACharEntity");
    virtual TINT Unk7F10C128();
    virtual void Vfn82() __asm__("fn_7F0FF768");
    virtual TINT Unk7F10C130();
    virtual void Vfn84() __asm__("fn_7F109268");
    virtual void Vfn85() __asm__("fn_7F10B7E0");
    virtual TINT Unk7F10C138();
    virtual TINT Unk7F10C140();
    virtual void Vfn88() __asm__("fn_7F10A41C");
    virtual void Vfn89() __asm__("fn_7F10A030");
    virtual void Vfn90() __asm__("fn_7F10C414");
    virtual TINT VfnUnk7F10BA34() __asm__("fn_7F10BA34");
    virtual void Pure92() = 0;
    virtual void Pure93() = 0;
    virtual TINT Unk7F10BA9C();
    virtual void Vfn95() __asm__("fn_7F1007B8");
    virtual TUnkSlot96 *UnkSlot96() = 0;
    virtual void Pure97() = 0;
    virtual void Pure98() = 0;
    virtual void Pure99() = 0;
    virtual void Pure100() = 0;
    virtual void Pure101() = 0;
    virtual void Pure102() = 0;
    virtual TINT Unk7F10C148();
    virtual TINT Unk7F10C150();
    virtual void Pure105() = 0;
    virtual TFLOAT UnkSlot106() = 0;
    virtual void Pure107() = 0;
    virtual TINT Unk7F10C158();
    virtual void Pure109() = 0;
    virtual void Pure110() = 0;
    virtual void Pure111() = 0;
    virtual void Vfn112() __asm__("fn_7F102094");
    virtual void Vfn113() __asm__("fn_7F101D98");
    virtual void Vfn114() __asm__("fn_7F102B80");
    virtual void Vfn115() __asm__("fn_7F104318");
    virtual void Unk7F104BF4();
    virtual void Vfn117() __asm__("fn_7F104CA4");
    virtual void Vfn118() __asm__("fn_7F1054E0");
    virtual void Vfn119() __asm__("fn_7F10833C");
    virtual void Vfn120() __asm__("fn_7F107E6C");
    virtual void Vfn121() __asm__("fn_7F105430");
    virtual void Vfn122() __asm__("fn_7F109620");
    virtual void Vfn123() __asm__("fn_7F10991C");
    virtual void Vfn124() __asm__("fn_7F10A698");
    virtual void Vfn125() __asm__("fn_7F10A984");
    virtual void Vfn126() __asm__("fn_7F1058AC");
    virtual void Vfn127() __asm__("fn_7F10C258");
    virtual void Vfn128() __asm__("fn_7F10C1B8");
    virtual TINT Unk7F10C160();
    virtual TINT Unk7F10C168();
    virtual void Vfn131() __asm__("fn_7F1063B4");
    virtual TBOOL VfnUnk7F1097FC(TINT a_iUnk) __asm__("fn_7F1097FC");
    virtual void Vfn133() __asm__("fn_7F1067F4");
    virtual void Vfn134() __asm__("fn_7F106EBC");
    virtual void Vfn135() __asm__("fn_7F107134");
    virtual void Vfn136() __asm__("fn_7F107424");
    virtual void Vfn137() __asm__("fn_7F1095CC");
    virtual void Vfn138() __asm__("fn_7F108418");
    virtual void Vfn139() __asm__("fn_7F105FBC");
    virtual void Vfn140() __asm__("fn_7F105C64");
    virtual void Vfn141() __asm__("fn_7F105B84");
    virtual TINT Unk7F10C170();
    virtual void Vfn143() __asm__("fn_7F106240");
    virtual void Vfn144() __asm__("fn_7F1064C0");
    virtual void Vfn145() __asm__("fn_7F106590");
    virtual TINT Unk7F10C178();
    virtual void Vfn147() __asm__("fn_7F105354");
    virtual TINT Unk7F10C180();
    virtual void Vfn149() __asm__("fn_7F1066D8");
    virtual TINT Unk7F10C188();
    virtual void Vfn151() __asm__("fn_7F108270");
    virtual TINT Unk7F10C190();
    virtual void Vfn153() __asm__("fn_7F10C32C");
    virtual TINT Unk7F10C198();
    virtual void Vfn155() __asm__("fn_7F10986C");
    virtual void Unk7F10C1A0();
    virtual TINT Unk7F10C1A4();
    virtual TBOOL VfnUnk7F10C4CC(TINT a_iUnk) __asm__("fn_7F10C4CC");
    virtual void Vfn159() __asm__("fn_7F10BD4C");

    TBOOL Unk7F1088E4() __asm__("fn_7F1088E4");
    void Unk7F108814(TINT a_iUnk) __asm__("fn_7F108814");
    void Unk7F109DA8() __asm__("fn_7F109DA8");
    TVector4 Unk7F10BC6C() __asm__("fn_7F10BC6C");
    TFLOAT Unk7F10BCCC() __asm__("fn_7F10BCCC");
    void SetState(TINT a_iState) __asm__("fn_7F0C2090");

    TUINT8 m_aUnk170[0x40];
    TUnk1B0 *m_pUnk1B0;
    TUINT8 m_aUnk1B4[0x08];
    TUINT32 m_uiUnk1BC;
    TUINT8 m_aUnk1C0[0x48];
    TINT m_iUnk208;
    TUINT8 m_aUnk20C[0x34];
    TUnk7F0933C8 m_oUnk240;
    TUnk7F0933C8 m_oUnk310;
    TUnk7F0933C8 m_oUnk3E0;
    TUINT8 m_aUnk4B0[0x0C];
    TFLOAT m_fUnk4BC;
    TUINT8 m_aUnk4C0[0x20];
};

TDEFINE_CLASS_NORUNTIME(APlayerEntity, ACharEntity, 0x0, 1);

TINT APlayerEntity::Unk7F10C128() { return -1; }
TINT APlayerEntity::Unk7F10C130() { return m_iUnk208; }
TINT APlayerEntity::Unk7F10C138() { return 0; }
TINT APlayerEntity::Unk7F10C140() { return 0; }
TINT APlayerEntity::Unk7F10C148() { return -1; }
TINT APlayerEntity::Unk7F10C150() { return 0; }
TINT APlayerEntity::Unk7F10C158() { return -1; }
TINT APlayerEntity::Unk7F10C160() { return 0; }
TINT APlayerEntity::Unk7F10C168() { return 0; }
TINT APlayerEntity::Unk7F10C170() { return 0; }
TINT APlayerEntity::Unk7F10C178() { return 0; }
TINT APlayerEntity::Unk7F10C180() { return 0; }
TINT APlayerEntity::Unk7F10C188() { return 0; }
TINT APlayerEntity::Unk7F10C190() { return 0; }
TINT APlayerEntity::Unk7F10C198() { return 0; }
TINT APlayerEntity::Unk7F10C1A4() { return 1; }
TFLOAT APlayerEntity::Unk7F10C1AC() { return ms_pUnk80135580->m_fUnk58; }
TINT APlayerEntity::Unk7F10BA9C() { return 0x34; }
void APlayerEntity::Unk7F104BF4() {}
void APlayerEntity::Unk7F10C1A0() {}

TINT fn_7F169F80(TFLOAT a_fValue) __asm__("fn_7F169F80");

void APlayerEntity::VfnUnk7F0FF3DC()
{
    Vfn41()->m_fUnk44 = ms_pUnk80135580->m_fUnk14;
    Vfn18()->m_fUnk28 = ms_pUnk80135580->m_fUnk24;
    Vfn18();
}

void APlayerEntity::Unk7F108814(TINT a_iUnk)
{
    m_iUnk208 = a_iUnk;
    if (a_iUnk != 0) {
        Vfn41()->Unk7F0C1170(TVector4::VEC_ZERO);
    }
    if (!m_oUnk240.IsActive()) {
        m_oUnk3E0.Unk7F093670(m_mUnk10);
        m_oUnk240.Unk7F093A6C();
    }
}

TBOOL APlayerEntity::Unk7F1088E4()
{
    if (m_iUnk120 == 0)
        return VfnUnk7F10C4CC(m_iUnk0C) != 0;
    return TTRUE;
}

TBOOL APlayerEntity::VfnUnk7F1097FC(TINT a_iUnk)
{
    TUnkSlot96 *pSlot = UnkSlot96();
    return pSlot->m_iUnk44 == a_iUnk || pSlot->m_iUnk48 == a_iUnk || pSlot->m_iUnk4C == a_iUnk;
}

void APlayerEntity::Unk7F109DA8()
{
    SetState(UnkSlot96()->m_iUnk00);
    m_uiUnk1BC &= ~0xC00u;
    m_fUnk4BC = 0.0f;
}

TVector4 APlayerEntity::Unk7F10BC6C()
{
    return m_vUnk140 * 1.7f;
}

TFLOAT APlayerEntity::Unk7F10BCCC()
{
    switch (m_iUnk134) {
    case 1:
        return ms_pUnk80135580->m_fUnk124;
    case 2:
        return ms_pUnk80135580->m_fUnk128;
    case 4:
        return ms_pUnk80135580->m_fUnk130;
    case 3:
        return ms_pUnk80135580->m_fUnk12C;
    case 5:
        return ms_pUnk80135580->m_fUnk134;
    default:
        return 0.0f;
    }
}
