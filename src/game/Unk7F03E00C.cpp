// Stub written by tools/gen_class_stubs.py: only the registration of
// class AFlythroughState: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"
#include "game/TUnk80135098.h"

extern const TFLOAT lbl_80049438[] __asm__("lbl_80049438");

class AScriptedCamera {
public:
    TBOOL IsAnimating();
    void StopAnimation();
};

class TUnkCameraManager {
public:
    TUINT8 m_aUnk[0xC];
    AScriptedCamera *m_pCamera;
};

class TUnkStateMgr {
public:
    TBOOL Unk7F046690() __asm__("fn_7F046690");
    void Unk7F0465E4(TFLOAT a_fValue) __asm__("fn_7F0465E4");
};

class TUnk7F0C54F4 {
public:
    void Unk7F0C54F4(TINT a_iUnk, TFLOAT a_fDelta) __asm__("fn_7F0C54F4");
};

class TUnk7F10E558 {
public:
    void Unk7F10E558(TFLOAT a_fDelta) __asm__("fn_7F10E558");
};

class TUnk7F15EB28 {
public:
    void Unk7F15EB28(TFLOAT a_fDelta) __asm__("fn_7F15EB28");
};

class TUnk7F15560Prefix {
public:
    TUINT8 m_aUnk[0x354];
};

class TUnk80135560 : public TUnk7F15560Prefix {
public:
    virtual void Unk0();
    virtual void Unk1();
    virtual void Unk2(TFLOAT a_fDelta);
};

class TUnk7F090230 {
public:
    void Unk7F090230(TFLOAT a_fDelta) __asm__("fn_7F090230");
};

class TUnk7F13B6EC {
public:
    void Unk7F13BC4C(TFLOAT a_fDelta);
};

class TUnk7F14500C {
public:
    void Unk7F14500C(TFLOAT a_fDelta) __asm__("Unk7F14500C__12TUnk7F144F04f");
};

class TUnk7F02218C {
public:
    void Unk7F02218C(TFLOAT a_fDelta) __asm__("fn_7F02218C");
};

class TUnk7F1353C8Global {
public:
    void Unk7F0767AC(TFLOAT a_fDelta) __asm__("fn_7F0767AC");
};

extern TUnkCameraManager *lbl_80135134 __asm__("lbl_80135134");
extern TUnkStateMgr *lbl_801351C8 __asm__("lbl_801351C8");
extern TUnk80135098 *lbl_80135098 __asm__("lbl_80135098");
extern TUnk7F0C54F4 *lbl_8013552C __asm__("lbl_8013552C");
extern TUnk7F10E558 *lbl_8013558C __asm__("lbl_8013558C");
extern TUnk7F15EB28 *lbl_80135630 __asm__("lbl_80135630");
extern TUnk80135560 *lbl_80135560 __asm__("lbl_80135560");
extern TUnk7F090230 *lbl_8013530C __asm__("lbl_8013530C");
extern TUnk7F13B6EC *lbl_801355B0 __asm__("lbl_801355B0");
extern TUnk7F14500C *lbl_801355BC __asm__("lbl_801355BC");
extern TUnk7F02218C *lbl_801350F0 __asm__("lbl_801350F0");
extern TUnk7F1353C8Global *lbl_80135248 __asm__("lbl_80135248");

class AGameState {
public:
    virtual TClass *GetClass() const;
    static TClass ms_oClass;
    TBOOL OnUpdate(TFLOAT a_fDeltaTime) __asm__("fn_7F0453F4");
};

class AFlythroughState : public AGameState {
    TDECLARE_CLASS();

public:
    TBOOL OnUpdate(TFLOAT a_fDeltaTime);

    TUINT8 m_aUnk[0x34];
    TINT m_iState;   // 0x38
    TINT m_iUnk3C;   // 0x3c
};

TDEFINE_CLASS_EXTERN(AFlythroughState, AGameState, 0x10000, 4);

TBOOL AFlythroughState::OnUpdate(TFLOAT a_fDeltaTime)
{
    switch (m_iState) {
    case 0:
        if (!lbl_80135134->m_pCamera->IsAnimating()) {
            m_iState = 1;
            lbl_801351C8->Unk7F0465E4(lbl_80049438[0]);
        }
        break;
    case 1:
        if (!lbl_801351C8->Unk7F046690()) {
            m_iState = 2;
            return TTRUE;
        }
        break;
    case 2:
        return TTRUE;
    }

    if ((lbl_80135098->Unk7F00A960(0x20) == 1 && !lbl_801351C8->Unk7F046690()) ||
        (m_iState != 1 && m_iUnk3C == 1)) {
        lbl_80135134->m_pCamera->StopAnimation();
        lbl_801351C8->Unk7F0465E4(lbl_80049438[0]);
        m_iState = 1;
        m_iUnk3C = 0;
    }

    lbl_8013552C->Unk7F0C54F4(0, a_fDeltaTime);
    lbl_8013558C->Unk7F10E558(a_fDeltaTime);
    lbl_80135630->Unk7F15EB28(a_fDeltaTime);
    lbl_80135560->Unk2(a_fDeltaTime);
    lbl_8013530C->Unk7F090230(a_fDeltaTime);
    lbl_801355B0->Unk7F13BC4C(a_fDeltaTime);
    lbl_801355BC->Unk7F14500C(a_fDeltaTime);
    lbl_801350F0->Unk7F02218C(a_fDeltaTime);
    lbl_80135248->Unk7F0767AC(a_fDeltaTime);
    return AGameState::OnUpdate(a_fDeltaTime);
}
