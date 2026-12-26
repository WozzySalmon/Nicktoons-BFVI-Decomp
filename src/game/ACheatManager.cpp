// The cheats.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TMath.h"
#include "toshi/TMemory.h"
#include "toshi/TUtil.h"
#include "game/ALocaleString.h"
#include "game/ACheatManager.h"
#include "game/APlayer.h"

ACheatManager *ACheatManager::ms_pSingleton = TNULL;

// The codes on the pad: numbers in m_aiButtons, and what each does.
struct PadCode {
    TINT m_aiKeys[ACheatManager::MAX_KEYS]; // 0x0
    TINT m_iNumKeys;                       // 0x28
    void (*m_fnRun)();                     // 0x2C
};

extern const PadCode g_aPadCodes[5] = {
    { { 0, 4, 1, 4, 1, 0 }, 6, APlayer::ToggleUnlimitedHealth },
    { { 0, 4, 0, 4, 0, 0 }, 6, APlayer::ToggleUnlimitedPower },
    { { 0, 4, 1, 4, 1, 1 }, 6, APlayer::ToggleDamageBoost },
    { { 0, 4, 1, 4, 2, 1 }, 6, APlayer::ToggleHalfPowerDrain },
    { { 0, 4, 1, 4, 2, 2 }, 6, APlayer::ToggleExtraAmmoSlot },
};

ACheatManager::ACheatManager()
    : m_iPos1(0), m_iPos2(0), m_bEnabled(TFALSE), m_bUnused60(TTRUE)
{
    TUtil::MemSet(&m_abHeld, 0, sizeof(m_abHeld));
    for (TINT i = 0; i < NUM_CONTROLLERS; i++) {
        m_aButtons[i].Create(NUM_BUTTONS, TNULL);
        m_aHoldButtons[i].Create(NUM_HOLD_BUTTONS, TNULL);
    }
    Clear();
    InitButtons();
    InitHoldButtons();
    InitCheats();
}

ACheatManager::~ACheatManager() {}

void ACheatManager::InitButtons()
{
    m_aiButtons[0] = 0x10001;
    m_aiButtons[1] = 0x10003;
    m_aiButtons[2] = 0x10004;
    m_aiButtons[3] = 0x10002;
    m_aiButtons[4] = 0x10009;
    m_aiButtons[5] = 0x1000A;
    m_aiButtons[6] = 0x1000B;
    m_aiButtons[7] = 0x1000C;
    for (TINT i = 0; i < NUM_BUTTONS; i++) {
        for (TINT j = 0; j < NUM_CONTROLLERS; j++)
            m_aButtons[j].AddButton(m_aiButtons[i]);
    }
}

void ACheatManager::InitHoldButtons()
{
    m_aiHoldButtons[0] = 0x1000D;
    for (TINT i = 0; i < NUM_HOLD_BUTTONS; i++) {
        for (TINT j = 0; j < NUM_CONTROLLERS; j++)
            m_aHoldButtons[j].AddButton(m_aiHoldButtons[i]);
    }
}

void ACheatManager::Enable(TBOOL a_bEnable, TBOOL a_bUnused60)
{
    if (!m_bEnabled && a_bEnable)
        Clear();
    m_bEnabled = a_bEnable;
    m_bUnused60 = a_bUnused60;
}

void ACheatManager::Update()
{
    if (!m_bEnabled)
        return;
    for (TINT i = 0; i < NUM_CONTROLLERS; i++) {
        m_aButtons[i].Update();
        m_aHoldButtons[i].Update();
    }
    if (!UpdateHoldButtons())
        return;

    AInputManager2 *pInput = AInputManager2::ms_pSingleton;
    TBOOL bAlwaysFalse = TFALSE;
    TBOOL bPressed = TFALSE;
    TINT iNumControllers = pInput->GetConnectedDeviceCount();
    for (TINT i = 0; i < iNumControllers; i++) {
        if (m_abHeld[i] == TTRUE) {
            m_aButtons[i].m_pDevice = (TInputDevice *)pInput->GetControllerHandle(i)->m_pDevice;
            for (TINT j = 0; j < NUM_BUTTONS; j++) {
                TINT iButton = m_aiButtons[j];
                if (m_aButtons[i].IsButtonPressed(iButton)) {
                    if (i == 0) {
                        m_aiKeys1[m_iPos1++] = iButton;
                        TMath::Wrap(m_iPos1, 0, MAX_KEYS - 1);
                    } else if (i == 1) {
                        m_aiKeys2[m_iPos2++] = iButton;
                        TMath::Wrap(m_iPos2, 0, MAX_KEYS - 1);
                    }
                    bPressed = TTRUE;
                }
            }
        }
    }
    if (bPressed || bAlwaysFalse) {
        CheckCodes(m_aiKeys1, m_iPos1, 0);
        CheckCodes(m_aiKeys2, m_iPos2, 1);
    }
}

void ACheatManager::CheckCodes(const T2Array<TINT, MAX_KEYS> &a_raiKeys, TINT a_iPos, TINT a_iController)
{
    TINT iNumCodes = 5;
    const PadCode *pCode = &g_aPadCodes[0];
    for (TINT i = 0; i < iNumCodes; pCode++, i++) {
        TBOOL bMatches = TTRUE;
        TINT iPos = a_iPos - 1;
        TINT iKey = pCode->m_iNumKeys - 1;
        while (iPos != a_iPos && iKey >= 0) {
            if (iPos < 0)
                iPos = MAX_KEYS - 1;
            if (a_raiKeys[iPos] != m_aiButtons[g_aPadCodes[i].m_aiKeys[iKey]]) {
                bMatches = TFALSE;
                break;
            }
            iPos--;
            iKey--;
        }
        if (bMatches) {
            m_oController = *AInputManager2::ms_pSingleton->GetControllerHandle(a_iController);
            pCode->m_fnRun();
            Clear();
            m_oController = AInputDeviceHandle();
            return;
        }
    }
}

void ACheatManager::Clear()
{
    TUtil::MemSet(&m_aiKeys1, 0, sizeof(m_aiKeys1));
    TUtil::MemSet(&m_aiKeys2, 0, sizeof(m_aiKeys2));
    m_iPos1 = 0;
    m_iPos2 = 0;
}

TBOOL ACheatManager::UpdateHoldButtons()
{
    AInputManager2 *pInput = AInputManager2::ms_pSingleton;
    TBOOL bAlwaysFalse = TFALSE;
    TINT iNumControllers = pInput->GetConnectedDeviceCount();
    for (TINT i = 0; i < iNumControllers; i++) {
        m_abHeld[i] = TTRUE;
        TInputDevice *pDevice = (TInputDevice *)pInput->GetControllerHandle(i)->m_pDevice;
        m_aHoldButtons[i].m_pDevice = pDevice;
        for (TINT j = 0; j < NUM_HOLD_BUTTONS; j++) {
            AInputButtons &rButtons = m_aHoldButtons[i];
            const TINT &riButton = m_aiHoldButtons[j];
            if (!rButtons.IsButtonHeld(riButton)) {
                m_abHeld[i] = TFALSE;
                break;
            }
        }
    }
    return m_abHeld[0] || m_abHeld[1] || bAlwaysFalse;
}

void ACheatManager::InitCheats()
{
    m_aCheats[0].m_uiCode = 0x49ED;
    m_aCheats[0].m_iText = ALocaleString::CHEAT_Invulnerability;
    m_aCheats[0].m_fnSet = APlayer::SetCheat;
    m_aCheats[0].m_fnGet = APlayer::GetCheat;
    m_aCheats[1].m_uiCode = 0x6017;
    m_aCheats[1].m_iText = ALocaleString::CHEAT_UnlimitedPower;
    m_aCheats[1].m_fnSet = APlayer::SetCheat;
    m_aCheats[1].m_fnGet = APlayer::GetCheat;
    m_aCheats[2].m_uiCode = 0x13D46;
    m_aCheats[2].m_iText = ALocaleString::CHEAT_DamageBoost;
    m_aCheats[2].m_fnSet = APlayer::SetCheat;
    m_aCheats[2].m_fnGet = APlayer::GetCheat;
    m_aCheats[3].m_uiCode = 0x173BF;
    m_aCheats[3].m_iText = ALocaleString::CHEAT_HalfPowerDrain;
    m_aCheats[3].m_fnSet = APlayer::SetCheat;
    m_aCheats[3].m_fnGet = APlayer::GetCheat;
    m_aCheats[4].m_uiCode = 0x11E7A;
    m_aCheats[4].m_iText = ALocaleString::CHEAT_ExtraAmmoSlot;
    m_aCheats[4].m_fnSet = APlayer::SetCheat;
    m_aCheats[4].m_fnGet = APlayer::GetCheat;
    for (TINT i = 0; i < NUM_CHEATS; i++)
        m_aCheats[i].m_bFound = TFALSE;
}

void ACheatManager::SetFoundFlags(TINT a_iFlags)
{
    for (TINT i = 0; i < NUM_CHEATS; i++) {
        TUINT32 uiFlag = 1 << i;
        m_aCheats[i].m_bFound = (a_iFlags & uiFlag) != 0;
    }
}

void ACheatManager::SetFound(TINT a_iCheat, TBOOL a_bFound)
{
    m_aCheats[a_iCheat].m_bFound = a_bFound;
}

void ACheatManager::SetValue(TINT a_iCheat, TINT a_iValue)
{
    Cheat &rCheat = m_aCheats[a_iCheat];
    if (rCheat.m_fnGet(a_iCheat) != a_iValue)
        rCheat.m_fnSet(a_iValue, a_iCheat);
}

TUINT32 ACheatManager::GetCode(TINT a_iCheat)
{
    return m_aCheats[a_iCheat].m_uiCode;
}

TINT ACheatManager::GetText(TINT a_iCheat)
{
    return m_aCheats[a_iCheat].m_iText;
}

TBOOL ACheatManager::IsFound(TINT a_iCheat)
{
    return m_aCheats[a_iCheat].m_bFound;
}

TINT ACheatManager::GetValue(TINT a_iCheat)
{
    return m_aCheats[a_iCheat].m_fnGet(a_iCheat);
}

// A removed function; only its number is left.
static TSTRIPPED TFLOAT ACheatManager_Stripped() { return -1.0f; }
