// Registers class AConfirmationState.
// Partly decompiled: some class layouts may still be placeholders of the right size.
#include <new>
#include "toshi/TObject.h"
#include "game/ABaseMenuState.h"

class AConfirmationState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    virtual ~AConfirmationState();
    AConfirmationState(void *a_pText1, void *a_pText2, void *a_pText3,
                       TINT *a_pOutFlag, TBOOL a_bFlag);

    virtual TBOOL Unk7F045AFC() __asm__("fn_7F03D39C");
    virtual void OnInsertion() __asm__("fn_7F03D0D4");
    virtual void OnRemoval() __asm__("fn_7F03D194");
    virtual void OnActivate() __asm__("fn_7F03D21C");
    virtual void OnDeactivate() __asm__("fn_7F03D298");
    virtual TBOOL Unk7F045B0C() __asm__("fn_7F03D3A4");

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
