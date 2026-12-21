// Stub written by tools/gen_class_stubs.py: only the registration of
// class ASamPeelerSuit: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class ASam : public TObject {
public:
    ASam() __asm__("fn_7F116F04");
    virtual ~ASam();

    void Unk7F0C23A4(void *a_pArg) __asm__("fn_7F0C23A4");
    void SetState(TINT a_iState) __asm__("fn_7F0C2090");
    TBOOL Unk7F0C471C() __asm__("fn_7F0C471C");

    static TClass ms_oClass;
};

struct TUnk7F119B44Inner {
    TUINT8 m_aUnk00[0x04];
    TINT m_iUnk04;
    TINT m_iUnk08;
    TFLOAT m_fUnk0C;
    TFLOAT m_fUnk10;
    TFLOAT m_fUnk14;
    TFLOAT m_fUnk18;
    TFLOAT m_fUnk1C;
    TFLOAT m_fUnk20;
    TUINT8 m_aUnk24[0x78 - 0x24];
    TFLOAT m_fUnk78;
};

struct TUnk7F119B44Mid {
    TUINT8 m_aUnk[0x14];
    TUnk7F119B44Inner *m_pUnk14;
};

class TUnk7F119B44 {
public:
    ~TUnk7F119B44();
    void Unk7F11A31C();

    TUINT8 m_aUnk00[0x18];
    TINT m_iUnk18;
    TINT m_iUnk1C;
    void *m_pUnk20;
};

class ASamPeelerSuit : public ASam {
    TDECLARE_CLASS();

public:
    virtual ~ASamPeelerSuit() {};

    virtual void Vfn_3() __asm__("fn_7F11A904");
    virtual void Vfn_4() __asm__("fn_7F0C4788");
    virtual void Vfn_5() __asm__("fn_7F11A854");
    virtual void Vfn_6() __asm__("fn_7F11A8AC");
    virtual void Vfn_7() __asm__("Destroy__11ABaseEntity");
    virtual void Vfn_8() __asm__("fn_7F0FF3DC");
    virtual void Unk7F11A834(void *a_pArg);
    virtual void Vfn_10() __asm__("fn_7F0C27FC");
    virtual void Vfn_11() __asm__("fn_7F10A088");
    virtual void Vfn_12() __asm__("fn_7F1080C8");
    virtual void Vfn_13() __asm__("fn_7F0C2870");
    virtual void Vfn_14() __asm__("fn_7F0C289C");
    virtual void Vfn_15() __asm__("fn_7F0CC3F0");
    virtual void Vfn_16() __asm__("fn_7F0CC3F8");
    virtual void Vfn_17() __asm__("Unk7F0C4A00__11ACharEntity");
    virtual void Vfn_18() __asm__("fn_7F0CC400");
    virtual void Vfn_19() __asm__("fn_7F11A990");
    virtual void Vfn_20() __asm__("fn_7F0C457C");
    virtual void Vfn_21() __asm__("OnTouched__11ABaseEntityPvN21");
    virtual void Vfn_22() __asm__("fn_7F101A4C");
    virtual void Vfn_23() __asm__("Unk7F0C4A08__11ACharEntity");
    virtual void Vfn_24() __asm__("Unk7F10C1AC__13APlayerEntity");
    virtual void Vfn_25() __asm__("Unk7F0C2988__11ABaseEntity");
    virtual void Vfn_26() __asm__("fn_7F0C2284");
    virtual void Vfn_27() __asm__("fn_7F0C29C4");
    virtual void Vfn_28() __asm__("Unk7F0C2990__11ABaseEntity");
    virtual void Vfn_29() __asm__("Unk7F0C2998__11ABaseEntity");
    virtual void Vfn_30() __asm__("fn_7F0C29A0");
    virtual void Vfn_31() __asm__("Unk7F0C29AC__11ABaseEntity");
    virtual void Vfn_32() __asm__("Unk7F0C29B4__11ABaseEntity");
    virtual void Vfn_33() __asm__("fn_7F0C22DC");
    virtual void Vfn_34() __asm__("fn_7F101138");
    virtual void Vfn_35() __asm__("fn_7F11AB34");
    virtual void Vfn_36() __asm__("fn_7F0CC408");
    virtual TINT Unk7F11B480() const;
    virtual void Vfn_38() __asm__("Unk7F0C49F0__11ACharEntity");
    virtual void Vfn_39() __asm__("Unk7F0C49F8__11ACharEntity");
    virtual void Vfn_40() __asm__("Unk7F0C4848__11ACharEntity");
    virtual void Vfn_41() __asm__("Unk7F1171A8__4ASam");
    virtual void Vfn_42() __asm__("Unk7F0C4A28__11ACharEntity");
    virtual void Vfn_43() __asm__("Unk7F0C4A34__11ACharEntity");
    virtual void Vfn_44() __asm__("Unk7F0C4A40__11ACharEntity");
    virtual void Vfn_45() __asm__("fn_7F1085C4");
    virtual void Vfn_46() __asm__("Unk7F0C4A4C__11ACharEntity");
    virtual void Vfn_47() __asm__("fn_7F108A30");
    virtual void Vfn_48() __asm__("fn_7F108B2C");
    virtual void Vfn_49() __asm__("Unk7F0C4A54__11ACharEntity");
    virtual void Vfn_50() __asm__("Unk7F0C4A5C__11ACharEntity");
    virtual void Vfn_51() __asm__("fn_7F1078A0");
    virtual void Vfn_52() __asm__("fn_7F107AE4");
    virtual void Vfn_53() __asm__("fn_7F11709C");
    virtual void Vfn_54() __asm__("fn_7F1170E4");
    virtual void Vfn_55() __asm__("fn_7F0C2F78");
    virtual void Vfn_56() __asm__("fn_7F0C3440");
    virtual void Vfn_57() __asm__("fn_7F1073D8");
    virtual void Vfn_58() __asm__("fn_7F0C3174");
    virtual void Vfn_59() __asm__("fn_7F108944");
    virtual void Vfn_60() __asm__("fn_7F0C3EA4");
    virtual void Vfn_61() __asm__("fn_7F1055E8");
    virtual void Vfn_62() __asm__("fn_7F0FF6D8");
    virtual void Vfn_63() __asm__("fn_7F107BD4");
    virtual void Vfn_64() __asm__("Unk7F0C4A88__11ACharEntity");
    virtual void Vfn_65() __asm__("fn_7F10BB74");
    virtual void Vfn_66() __asm__("fn_7F108C8C");
    virtual void Vfn_67() __asm__("Unk7F0C4A9C__11ACharEntity");
    virtual void Vfn_68() __asm__("Unk7F0C4AA4__11ACharEntity");
    virtual void Vfn_69() __asm__("Unk7F0C4AA8__11ACharEntity");
    virtual void Vfn_70() __asm__("fn_7F108D14");
    virtual void Vfn_71() __asm__("fn_7F108FA4");
    virtual void Vfn_72() __asm__("fn_7F109114");
    virtual void Vfn_73() __asm__("fn_7F1091BC");
    virtual void Vfn_74() __asm__("fn_7F0C3380");
    virtual void Vfn_75() __asm__("fn_7F0C33BC");
    virtual void Unk7F11B430();
    virtual TBOOL Unk7F11B454();
    virtual void Vfn_78() __asm__("Unk7F0C4AD4__11ACharEntity");
    virtual void Vfn_79() __asm__("Unk7F0C4AD8__11ACharEntity");
    virtual void Vfn_80() __asm__("Unk7F11815C__4ASam");
    virtual void Vfn_81() __asm__("fn_7F11AA68");
    virtual void Vfn_82() __asm__("Unk7F10C130__13APlayerEntity");
    virtual void Vfn_83() __asm__("fn_7F109268");
    virtual void Vfn_84() __asm__("fn_7F10B7E0");
    virtual void Vfn_85() __asm__("Unk7F117158__4ASam");
    virtual void Vfn_86() __asm__("Unk7F117178__4ASam");
    virtual void Vfn_87() __asm__("fn_7F10A41C");
    virtual void Vfn_88() __asm__("fn_7F10A030");
    virtual void Vfn_89() __asm__("fn_7F10C414");
    virtual void Vfn_90() __asm__("fn_7F10BA34");
    virtual TFLOAT Unk7F11B2B0() const;
    virtual TINT Unk7F11B490() const;
    virtual void Vfn_93() __asm__("Unk7F10BA9C__13APlayerEntity");
    virtual void Vfn_94() __asm__("fn_7F1007B8");
    virtual const TINT *Unk7F11B474() const;
    virtual TFLOAT Unk7F11B2C0() const;
    virtual TFLOAT Unk7F11B2D0() const;
    virtual TFLOAT Unk7F11B39C() const;
    virtual TFLOAT Unk7F11B3AC() const;
    virtual TFLOAT Unk7F11B3BC() const;
    virtual const TINT *Unk7F11B3CC() const;
    virtual void Vfn_102() __asm__("Unk7F10C148__13APlayerEntity");
    virtual TINT Unk7F11B568() const;
    virtual void Vfn_104() __asm__("fn_7F11B2E0");
    virtual TFLOAT Unk7F11B38C() const;
    virtual void Vfn_106() __asm__("fn_7F11B1F0");
    virtual TINT Unk7F11B23C(TINT a_iValue) const;
    virtual TINT Unk7F11B570() const;
    virtual TINT Unk7F11B578() const;
    virtual TINT Unk7F11B580() const;
    virtual void Vfn_111() __asm__("fn_7F102094");
    virtual void Vfn_112() __asm__("fn_7F101D98");
    virtual void Vfn_113() __asm__("fn_7F102B80");
    virtual void Vfn_114() __asm__("fn_7F104318");
    virtual void Vfn_115() __asm__("Unk7F104BF4__13APlayerEntity");
    virtual void Vfn_116() __asm__("fn_7F11AF70");
    virtual void Vfn_117() __asm__("fn_7F1054E0");
    virtual void Vfn_118() __asm__("fn_7F10833C");
    virtual void Vfn_119() __asm__("fn_7F107E6C");
    virtual void Vfn_120() __asm__("fn_7F105430");
    virtual void Vfn_121() __asm__("fn_7F109620");
    virtual void Vfn_122() __asm__("fn_7F10991C");
    virtual void Vfn_123() __asm__("fn_7F10A698");
    virtual void Vfn_124() __asm__("fn_7F10A984");
    virtual void Vfn_125() __asm__("fn_7F1058AC");
    virtual void Vfn_126() __asm__("fn_7F10C258");
    virtual void Vfn_127() __asm__("fn_7F10C1B8");
    virtual void Vfn_128() __asm__("fn_7F11B36C");
    virtual TINT Unk7F11B278(TINT a_iValue) const;
    virtual void Vfn_130() __asm__("fn_7F1063B4");
    virtual void Vfn_131() __asm__("fn_7F1097FC");
    virtual void Vfn_132() __asm__("fn_7F1067F4");
    virtual void Vfn_133() __asm__("fn_7F106EBC");
    virtual void Vfn_134() __asm__("fn_7F107134");
    virtual void Vfn_135() __asm__("fn_7F107424");
    virtual void Vfn_136() __asm__("fn_7F1095CC");
    virtual void Vfn_137() __asm__("fn_7F108418");
    virtual void Vfn_138() __asm__("fn_7F105FBC");
    virtual void Vfn_139() __asm__("fn_7F105C64");
    virtual void Vfn_140() __asm__("fn_7F105B84");
    virtual TINT Unk7F11B420(TINT a_iValue) const;
    virtual void Vfn_142() __asm__("fn_7F11B3D8");
    virtual void Vfn_143() __asm__("fn_7F1064C0");
    virtual void Vfn_144() __asm__("fn_7F106590");
    virtual TINT Unk7F11B1B8(TINT a_iValue) const;
    virtual void Vfn_146() __asm__("fn_7F105354");
    virtual TINT Unk7F11B294(TINT a_iValue) const;
    virtual void Vfn_148() __asm__("fn_7F1066D8");
    virtual void Vfn_149() __asm__("Unk7F10C188__13APlayerEntity");
    virtual TINT Unk7F11AB24() const;
    virtual TINT Unk7F11AB2C() const;
    virtual void Vfn_152() __asm__("fn_7F10C32C");
    virtual void Vfn_153() __asm__("Unk7F10C198__13APlayerEntity");
    virtual void Vfn_154() __asm__("fn_7F10986C");
    virtual void Vfn_155() __asm__("Unk7F10C1A0__13APlayerEntity");
    virtual void Vfn_156() __asm__("Unk7F10C1A4__13APlayerEntity");
    virtual void Vfn_157() __asm__("fn_7F10C4CC");
    virtual void Vfn_158() __asm__("fn_7F10BD4C");

    TUINT8 m_aUnk04[0x08];
    TINT16 m_iUnk0C;
    TUINT8 m_aUnk0E[0x74 - 0x0a];
    TUnk7F119B44Mid *m_pUnk78;
    TUINT8 m_aUnk7C[0x148];
    TINT8 m_iUnk1C4;
    TUINT8 m_aUnk1C5[0x510 - 0x1c5];
};

extern const TINT lbl_80065720[];
extern const TINT lbl_80065744[];

TDEFINE_CLASS_EXTERN(ASamPeelerSuit, ASam, 0x10000, 16);

void TUnk7F119B44::Unk7F11A31C() { m_iUnk18 = 0xff; }

TINT ASamPeelerSuit::Unk7F11AB24() const { return 0; }
TINT ASamPeelerSuit::Unk7F11AB2C() const { return 0; }
TINT ASamPeelerSuit::Unk7F11B568() const { return 1; }
TINT ASamPeelerSuit::Unk7F11B570() const { return 0; }
TINT ASamPeelerSuit::Unk7F11B578() const { return -1; }
TINT ASamPeelerSuit::Unk7F11B580() const { return 0; }

TFLOAT ASamPeelerSuit::Unk7F11B2B0() const {
    return m_pUnk78->m_pUnk14->m_fUnk0C;
}
TFLOAT ASamPeelerSuit::Unk7F11B2C0() const {
    return m_pUnk78->m_pUnk14->m_fUnk10;
}
TFLOAT ASamPeelerSuit::Unk7F11B2D0() const {
    return m_pUnk78->m_pUnk14->m_fUnk14;
}
TFLOAT ASamPeelerSuit::Unk7F11B38C() const {
    return m_pUnk78->m_pUnk14->m_fUnk78;
}
TFLOAT ASamPeelerSuit::Unk7F11B39C() const {
    return m_pUnk78->m_pUnk14->m_fUnk18;
}
TFLOAT ASamPeelerSuit::Unk7F11B3AC() const {
    return m_pUnk78->m_pUnk14->m_fUnk1C;
}
TFLOAT ASamPeelerSuit::Unk7F11B3BC() const {
    return m_pUnk78->m_pUnk14->m_fUnk20;
}
TINT ASamPeelerSuit::Unk7F11B480() const {
    return m_pUnk78->m_pUnk14->m_iUnk04;
}
TINT ASamPeelerSuit::Unk7F11B490() const {
    return m_pUnk78->m_pUnk14->m_iUnk08;
}
TINT ASamPeelerSuit::Unk7F11B420(TINT a_iValue) const {
    return a_iValue == 0x1f;
}
TINT ASamPeelerSuit::Unk7F11B278(TINT a_iValue) const {
    switch (a_iValue) {
    case 0x17: case 0x18: case 0x19: case 0x1a:
    case 0x1b: case 0x1c: case 0x1d: case 0x1e:
        return 1;
    default:
        return 0;
    }
}

const TINT *ASamPeelerSuit::Unk7F11B3CC() const { return lbl_80065720; }
const TINT *ASamPeelerSuit::Unk7F11B474() const { return lbl_80065744; }


TUnk7F119B44::~TUnk7F119B44() { TFree(m_pUnk20); }

TObject *ASamPeelerSuit::CreateTObjectInPlace(void *a_pPtr) {
    return (TObject *)new (a_pPtr) ASamPeelerSuit();
}

void ASamPeelerSuit::Unk7F11A834(void *a_pArg) { Unk7F0C23A4(a_pArg); }

TINT ASamPeelerSuit::Unk7F11B294(TINT a_iValue) const {
    return a_iValue == 0x19 || a_iValue == 0x1c;
}

TINT ASamPeelerSuit::Unk7F11B1B8(TINT a_iValue) const {
    switch (a_iValue) {
    case 0x1f:
    case 0x22:
    case 0x25:
    case 0x28:
        return 1;
    default:
        return 0;
    }
}

TINT ASamPeelerSuit::Unk7F11B23C(TINT a_iValue) const {
    if (m_iUnk1C4 > 3) {
        return 0x1d;
    }
    if (a_iValue == 0x17) {
        return 0x1a;
    }
    if (a_iValue == 0x1a) {
        return 0x17;
    }
    return -1;
}

void ASamPeelerSuit::Unk7F11B430() { SetState(0x52); }

TBOOL ASamPeelerSuit::Unk7F11B454() { return Unk7F0C471C(); }
