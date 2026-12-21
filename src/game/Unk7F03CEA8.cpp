// Stub written by tools/gen_class_stubs.py: only the registration of
// class AConfirmationState: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class ABaseMenuState : public TObject {
public:
    ABaseMenuState() __asm__("fn_7F044A50");
    virtual ~ABaseMenuState();

    virtual void Unk7F045094() __asm__("fn_7F045094");
    virtual TBOOL Unk7F04516C() __asm__("fn_7F04516C");
    virtual void Unk7F044B78() __asm__("fn_7F044B78");
    virtual void OnInsertion() __asm__("fn_7F044C28");
    virtual void OnRemoval() __asm__("fn_7F044C90");
    virtual void Unk7F045748() __asm__("fn_7F045748");
    virtual void Unk7F04568C() __asm__("fn_7F04568C");
    virtual void Unk7F044D04() __asm__("fn_7F044D04");
    virtual void Unk7F044D98() __asm__("fn_7F044D98");
    virtual TBOOL Unk7F045B04() __asm__("Unk7F045B04__10AGameState");
    virtual TBOOL Unk7F045064() __asm__("fn_7F045064");
    virtual TBOOL Unk7F045B14() __asm__("Unk7F045B14__10AGameState");
    virtual TINT Unk7F045174() __asm__("fn_7F045174");

    static TClass ms_oClass;

    TUINT8 m_aUnk04[0x15bc];
    TINT m_iUnk15C0;
    TUINT8 m_aUnk15C4[8];
};

class AConfirmationState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    virtual ~AConfirmationState();
    AConfirmationState(void *a_pText1, void *a_pText2, void *a_pText3,
                       TINT *a_pOutFlag, TBOOL a_bFlag);

    virtual TBOOL Unk7F04516C() __asm__("fn_7F03D39C");
    virtual void OnInsertion() __asm__("fn_7F03D0D4");
    virtual void OnRemoval() __asm__("fn_7F03D194");
    virtual void Unk7F044D04() __asm__("fn_7F03D21C");
    virtual void Unk7F044D98() __asm__("fn_7F03D298");
    virtual TBOOL Unk7F045064() __asm__("fn_7F03D3A4");

    TINT *m_pOutFlag;
    void *m_pText1;
    void *m_pText2;
    void *m_pText3;
    TBOOL m_bFlag;
    TINT m_iUnk15E0;
    TINT m_iUnk15E4;
};

TDEFINE_CLASS_EXTERN(AConfirmationState, ABaseMenuState, 0x10000, 4);

AConfirmationState::AConfirmationState(void *a_pText1, void *a_pText2, void *a_pText3,
                                       TINT *a_pOutFlag, TBOOL a_bFlag)
{
    m_pOutFlag = a_pOutFlag;
    m_pText1 = a_pText1;
    m_pText2 = a_pText2;
    m_pText3 = a_pText3;
    m_bFlag = a_bFlag;
    m_iUnk15E0 = 0;
    m_iUnk15E4 = 0;
    if (!a_bFlag) {
        m_iUnk15C0 = 1;
    }
    *m_pOutFlag = 0;
}

AConfirmationState::~AConfirmationState() {}
