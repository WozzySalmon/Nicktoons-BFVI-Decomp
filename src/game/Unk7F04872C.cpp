// AControllerHelpMenuState, the menu with a controller's layout and whether it
// vibrates, and ControllerHelpTrySavingState, which saves after that.
#include <new>
#include "toshi/TTextureNames.h"
#include "game/AControllerHelpMenuState.h"
#include "game/SaveLoadSKU.h"
#include "game/TUnk7F00A754.h"
#include "game/TUnk7F02EB14.h"
#include "game/TUnk7F06ListItem.h"
#include "game/TUnk7F10E30CEntry.h"
#include "game/TUnk7F18EC00.h"
#include "game/TUnk80135098.h"
#include "game/TUnk8013558C.h"
#include "game/TUnk80135224.h"
#include "game/TUnkStateMgr.h"
#include "toshi/TStringManager.h"

extern TUnk80135098 *lbl_80135098 __asm__("lbl_80135098");
extern TUnk7F00A754 *lbl_8013509C __asm__("lbl_8013509C");
extern TUnkStateMgr *lbl_801351C8 __asm__("lbl_801351C8");
extern TUnk7F02EB14 *lbl_80135138 __asm__("lbl_80135138");
extern TUnk7F0A7C60 *lbl_800AD584[] __asm__("lbl_800AD584");
extern TUnk7F18EC00 *lbl_80135774 __asm__("lbl_80135774");
extern TUnk80135224 *lbl_80135224 __asm__("lbl_80135224");

// The index of a controller.
TINT fn_7F00AA0C(void *a_pController) __asm__("fn_7F00AA0C");

class ControllerHelpTrySavingState : public SaveLoadSKU {
    TDECLARE_CLASS();

public:
    ControllerHelpTrySavingState(AControllerHelpMenuState *a_pMenu);
    virtual ~ControllerHelpTrySavingState() {}

    virtual void OnRemoval();

    AControllerHelpMenuState *m_pMenu; // 0x2D4
};

TDEFINE_CLASS(AControllerHelpMenuState, ABaseMenuState, 0x10000, 4);
TDEFINE_CLASS_NORUNTIME(ControllerHelpTrySavingState, SaveLoadSKU, 0x10000, 1);

ControllerHelpTrySavingState::ControllerHelpTrySavingState(AControllerHelpMenuState *a_pMenu) : SaveLoadSKU(lbl_800AD584[0], TTRUE)
{
    m_pMenu = a_pMenu;
}

void ControllerHelpTrySavingState::OnRemoval()
{
    TBOOL bDone = TFALSE;
    switch (Unk26()) {
    case -1:
    case -4:
    case 1:
        bDone = TTRUE;
        break;
    }
    m_pMenu->OnSaved(bDone);
    SaveLoadSKU::OnRemoval();
}

AControllerHelpMenuState::AControllerHelpMenuState()
{
    m_pLayoutItem = TNULL;
    m_pVibrationItem = TNULL;
    m_iOldLayout = 2;
    m_iOldVibration = 2;
    m_iSaved = 0;
    KeepSettings();
}

AControllerHelpMenuState::~AControllerHelpMenuState() {}

void AControllerHelpMenuState::OnInsertion()
{
    void *pText;
    if (Unk7F045174() == 8) {
        pText = lbl_80135774->Unk7F18ECE0(0x21b);
        TINT iIndex = fn_7F00AA0C(lbl_80135098->m_oUnk138.GetPointer());
        TStringManager::String16Format(m_awszLayout, 0x80, (const TWCHAR *)lbl_80135774->Unk7F18ECE0(0x21e), iIndex + 1);
        TStringManager::String16Format(m_awszVibration, 0x80, (const TWCHAR *)lbl_80135774->Unk7F18ECE0(0x21d), iIndex + 1);
    } else {
        pText = lbl_80135774->Unk7F18ECE0(0x21b);
        TStringManager::String16Copy(m_awszLayout, (const TWCHAR *)lbl_80135774->Unk7F18ECE0(0x21f), 0x80);
        TStringManager::String16Copy(m_awszVibration, (const TWCHAR *)lbl_80135774->Unk7F18ECE0(0x21c), 0x80);
    }

    void *apText[4];
    apText[0] = lbl_80135774->Unk7F18ECE0(0x217);
    apText[1] = lbl_80135774->Unk7F18ECE0(0x218);
    apText[2] = lbl_80135774->Unk7F18ECE0(0x219);
    apText[3] = lbl_80135774->Unk7F18ECE0(0x21a);
    void *pText4 = lbl_80135774->Unk7F18ECE0(0x42);
    void *pText5 = lbl_80135774->Unk7F18ECE0(0x3f);

    m_oUnk2C.Unk7F06BA6C(pText, lbl_80135224->m_pUnk58->m_aUnk34);
    m_pLayoutItem = m_oUnk2C.Unk7F06BB7C(m_awszLayout, TTRUE, lbl_80135224->m_pUnk58->m_aUnk1E4, lbl_80135224->m_pUnk58->m_aUnk33C);
    m_pLayoutItem->Unk7F06E0F8(apText[0], apText[1], TTRUE);
    m_pLayoutItem->Unk7F06E0F8(apText[2], apText[3], TTRUE);
    TINT iLayout = GetLayout();
    m_pLayoutItem->m_oUnk4BC.Unk7F06B25C(iLayout);
    m_pVibrationItem = m_oUnk2C.Unk7F06BB7C(m_awszVibration, TTRUE, lbl_80135224->m_pUnk58->m_aUnk1E4, lbl_80135224->m_pUnk58->m_aUnk33C);
    m_pVibrationItem->Unk7F06E0A4(pText4, TTRUE);
    m_pVibrationItem->Unk7F06E0A4(pText5, TTRUE);
    TINT iVibration = GetVibrationChoice(GetVibration());
    m_pVibrationItem->m_oUnk4BC.Unk7F06B25C(iVibration);
    m_oUnk2C.Unk7F06C580(lbl_80135224->m_pUnk58->m_aUnk374, lbl_80135224->m_pUnk58->m_aUnk3EC, lbl_80135224->m_pUnk58->m_aUnk590);
    m_oUnk2C.Unk7F06BD38(0);
    ABaseMenuState::OnInsertion();
}

void AControllerHelpMenuState::OnRemoval()
{
    switch (m_iUnk159C) {
    case 0:
    case 1:
        Unk7F044DEC();
        break;
    default:
        Unk7F044DEC();
        RestoreSettings();
        break;
    }
    ABaseMenuState::OnRemoval();
}

TBOOL AControllerHelpMenuState::OnUpdate(TFLOAT a_fDeltaTime)
{
    if (m_iSaved == 1)
        return TTRUE;
    TINT iLayout = m_pLayoutItem->GetCurrent();
    if (GetLayout() != iLayout)
        SetLayout(iLayout);
    TINT iVibration = m_pVibrationItem->GetCurrent();
    if (GetVibrationChoice(GetVibration()) != iVibration) {
        TUnk80135098Slot *pSlot = lbl_80135098->Unk7F00A484(m_pVibrationItem->m_iUnk874);
        SetVibration(GetVibrationOn(iVibration), TTRUE, pSlot->m_iUnk4);
    }
    if (m_oUnk2C.Unk7F06CBE0() == 1)
        m_iUnk159C = m_oUnk2C.GetUnk140();
    if (m_iUnk159C > -1) {
        if (Unk7F045174() == 8)
            return TTRUE;
        m_oUnk2C.Hide();
        m_oUnk2C.Unk7F06BF5C(TFALSE);
        ControllerHelpTrySavingState *pState = new ControllerHelpTrySavingState(this);
        pState->Unk17();
        lbl_801351C8->fn_7F0460C0(pState);
        return TFALSE;
    }
    m_oUnk15A0.Unk7F008E50(a_fDeltaTime);
    if (m_iUnk15C0 == 0 && m_oUnk15A0.Unk7F0097D0(0) != 0) {
        m_oUnk2C.Unk7F06C534();
        return TTRUE;
    }
    return AGameState::OnUpdate(a_fDeltaTime);
}

void AControllerHelpMenuState::OnSaved(TBOOL a_bDone)
{
    m_oUnk2C.Show();
    m_oUnk2C.Unk7F06BF5C(TTRUE);
    if (a_bDone == TTRUE) {
        lbl_80135138->m_iUnk74 = a_bDone;
        m_iSaved = a_bDone;
    } else {
        m_iSaved = 0;
        m_iUnk159C = -1;
        m_oUnk2C.Unk7F06B808();
    }
}

void AControllerHelpMenuState::KeepSettings()
{
    m_iOldLayout = GetLayout();
    m_iOldVibration = GetVibrationChoice(GetVibration());
}

TINT AControllerHelpMenuState::GetVibrationChoice(TINT a_iOn)
{
    if (a_iOn == 1)
        return 0;
    return 1;
}

TINT AControllerHelpMenuState::GetVibrationOn(TINT a_iChoice)
{
    switch (a_iChoice) {
    case 0:
        return 1;
    case 1:
        return 0;
    default:
        return 0;
    }
}

void AControllerHelpMenuState::RestoreSettings()
{
    SetVibration(GetVibrationOn(m_iOldVibration), TFALSE, 4);
    SetLayout(m_iOldLayout);
}

void AControllerHelpMenuState::SetVibration(TINT a_iOn, TBOOL a_bTry, TINT a_iController)
{
    TUnk80135098::TUnk138 oController = lbl_80135098->m_oUnk138;
    TUnk7F00A754 *pVibration = lbl_8013509C;
    TBOOL bHasController = oController.GetPointer() != TNULL;
    if (!bHasController) {
        pVibration->Unk7F00D180(a_iOn);
        if (a_iOn == 1 && a_bTry == 1 && a_iController != 4)
            pVibration->Unk7F00CE40(a_iController, 7, -1, 0, 0);
    } else {
        pVibration->Unk7F00D2D4(a_iOn, &oController);
        if (a_iOn == 1 && a_bTry == 1)
            pVibration->Unk7F00CE40(oController.GetIndex(), 7, -1, 0, 0);
    }
}

TINT AControllerHelpMenuState::GetVibration()
{
    TUnk80135098::TUnk138 oController = lbl_80135098->m_oUnk138;
    TUnk7F00A754 *pVibration = lbl_8013509C;
    TBOOL bHasController = oController.GetPointer() != TNULL;
    if (!bHasController)
        return pVibration->IsFlagged(1);
    return pVibration->Unk7F00D258(&oController);
}

TINT AControllerHelpMenuState::GetLayout()
{
    TUnk80135098 *pInput = lbl_80135098;
    TBOOL bHasController = pInput->m_oUnk138.GetPointer() != TNULL;
    if (!bHasController)
        return pInput->m_iUnk144;
    return pInput->Unk7F00A454(fn_7F00AA0C(pInput->m_oUnk138.GetPointer()));
}

void AControllerHelpMenuState::SetLayout(TINT a_iLayout)
{
    TUnk80135098 *pInput = lbl_80135098;
    TUnk80135098::TUnk138 oController = pInput->m_oUnk138;
    TBOOL bHasController = oController.GetPointer() != TNULL;
    if (!bHasController) {
        pInput->Unk7F00A3E4(a_iLayout);
    } else {
        TUnk7F10E30CEntry *pEntry = lbl_8013558C->Unk7F10E30C(&oController);
        pEntry->Unk7F0FECA8(a_iLayout);
    }
}
