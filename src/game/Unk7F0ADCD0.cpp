// Unit 0x7F0ADCD0-0x7F0AE6A4: AAutosaveState and AAutosaveManager
// (include/game/AAutosaveManager.h; OpenToshi's AAutosaveManager.cpp).
#include <new>
#include "toshi/TRenderName.h"
#include "game/AAutosaveManager.h"
#include "game/AMoviePlayer.h"
#include "game/PoolBlocks.h"
#include "game/SaveGameMenuStates.h"
#include "game/SaveLoadSKU.h"
#include "game/T2GUIFont.h"
#include "game/TUnk7F004000.h"
#include "game/TUnk80135098.h"
#include "game/TUnk80135224.h"
#include "toshi/T2Locale.h"
#include "toshi/TMemory.h"
#include "toshi/TUtil.h"

// The HUD, as far as it is used here.
class TUnk7F1353C8Global {
public:
    TFLOAT Unk7F076A70() __asm__("fn_7F076A70");
    TBOOL IsShown() const { return m_iUnk270 != 3; }

    TUINT8 m_aUnk00[0x270];
    TINT m_iUnk270; // 0x270: 3 when it is hidden
};

extern TUnk7F1353C8Global *lbl_80135248 __asm__("lbl_80135248");
extern T2GUIFont *lbl_80135214 __asm__("lbl_80135214");
extern TUnk7F004000 lbl_800AD55C __asm__("lbl_800AD55C");
// Its m_pUnk28, the save file.
extern TUnk7F0A7C60 *lbl_800AD584[] __asm__("lbl_800AD584");
extern TUnk80135098 *lbl_80135098;
extern TUnk80135224 *lbl_80135224;

// The state that saves in the background: AAutosaveManager runs it.
class AAutosaveState : public SaveLoadSKU {
    TDECLARE_CLASS();

public:
    AAutosaveState();
    virtual ~AAutosaveState() {};
};

TDEFINE_CLASS_NORUNTIME(AAutosaveState, SaveLoadSKU, 0x10000, 1);

AAutosaveState::AAutosaveState() : SaveLoadSKU(lbl_800AD584[0], TTRUE)
{
}

AAutosaveManager::AAutosaveManager()
    : m_eState(STATE_Idle), m_iIconState(ICONSTATE_Hidden), m_bEnabled(TTRUE), m_pAutosaveState(TNULL), m_iUnk35C(0)
{
    SetUpText();
}

AAutosaveManager::~AAutosaveManager()
{
    m_oText.RemoveSelf();
    delete m_pAutosaveState;
}

void AAutosaveManager::SetUpText()
{
    T2GUIFont *pFont = lbl_80135214;
    const TWCHAR *wszText = T2Locale::ms_pSingleton->GetString(0x19);
    m_oText.SetFont(pFont, pFont->GetTextWidth(wszText, 1.0f));
    m_oText.Unk7F071E48(wszText, TTRUE);
    m_oText.SetAnchors(8, 8);
}

void AAutosaveManager::OnSaveFinished(TINT a_iResult)
{
    m_eState = STATE_Idle;
    switch (a_iResult) {
    case 1:
        break;
    case -7: {
        RestoreSlot();
        m_eState = STATE_Idle;
        GetSingleton()->m_iUnk35C = 1;
        AChangedMemCardConfirmSaveMenuState *pMenu = new (g_apPoolBlocks[0]) AChangedMemCardConfirmSaveMenuState();
        pMenu->Unk7F050CE4(0x22);
        break;
    }
    default:
        RestoreSlot();
        break;
    }
}

void AAutosaveManager::RestoreSlot()
{
    TUtil::MemCopy(&lbl_800AD55C.m_pUnk28->m_pUnkC->GetSlot(lbl_800AD55C.m_iIndex), &m_oBackup, sizeof(m_oBackup));
}

void AAutosaveManager::CancelSave()
{
    m_pAutosaveState->CancelJob();
}

void AAutosaveManager::Update(TFLOAT a_fDeltaTime)
{
    switch (m_eState) {
    case STATE_Idle:
        break;
    case STATE_Start: {
        m_eState = STATE_Save;
        TINT iOldUnk = lbl_80135098->m_iUnk134;
        m_pAutosaveState = new AAutosaveState();
        lbl_80135098->Unk7F00A374(iOldUnk);
        break;
    }
    case STATE_Save:
        m_eState = STATE_Saving;
        m_pAutosaveState->Unk20();
        break;
    case STATE_Saving:
        if (m_pAutosaveState->OnUpdate(a_fDeltaTime) == TTRUE) {
            m_eState = STATE_Done;
            StartFade(ICONSTATE_FadeOut);
        }
        break;
    case STATE_Done: {
        TINT iResult = m_pAutosaveState->Unk26();
        delete m_pAutosaveState;
        m_pAutosaveState = TNULL;
        switch (iResult) {
        case 1:
            m_eState = STATE_Idle;
            break;
        case -7: {
            RestoreSlot();
            m_eState = STATE_Idle;
            lbl_800AD55C.Unk7F004CA0(1);
            GetSingleton()->m_iUnk35C = 1;
            AChangedMemCardConfirmSaveMenuState *pMenu = new (g_apPoolBlocks[0]) AChangedMemCardConfirmSaveMenuState();
            pMenu->Unk7F050CE4(0x22);
            break;
        }
        default: {
            m_eState = STATE_Failed;
            lbl_800AD55C.Unk7F004CA0(1);
            AFailedAutosaveMenuState *pMenu = new (g_apPoolBlocks[0]) AFailedAutosaveMenuState();
            pMenu->Unk7F050CE4(0x27);
            break;
        }
        }
        break;
    }
    }

    if (m_iIconState != ICONSTATE_Hidden) {
        UpdateFade(a_fDeltaTime);
        UpdateTextPosition();
    }
}

void AAutosaveManager::UpdateTextPosition()
{
    TUnk80135224Data *pStyle = lbl_80135224->m_pUnk58;
    T2GUITransform &rTransform = m_oText.GetTransform();
    if (lbl_80135248->IsShown())
        rTransform.SetTranslation(-pStyle->m_fUnk9C4, -pStyle->m_fUnk9CC - lbl_80135248->Unk7F076A70());
    else
        rTransform.SetTranslation(-pStyle->m_fUnk9C4, -pStyle->m_fUnk9C8);
}

void AAutosaveManager::Save()
{
    if (m_bEnabled && !AMoviePlayer::GetSingleton()->IsMoviePlaying() && m_eState == STATE_Idle) {
        m_eState = STATE_Start;
        StartFade(ICONSTATE_FadeIn);
        TUnk7F0A7C28Record &rSlot = lbl_800AD55C.m_pUnk28->m_pUnkC->GetSlot(lbl_800AD55C.m_iIndex);
        TUtil::MemCopy(&m_oBackup, &rSlot, sizeof(m_oBackup));
        rSlot.m_iUnk0 = 1;
        TUtil::MemCopy(&rSlot.m_oUnk4, lbl_800AD55C.m_pUnk2C, sizeof(rSlot.m_oUnk4));
    }
}

// The colour's last byte, from 0 to 1. Not a member: its constant would then
// be written in the file with the element's vtable too.
static inline TFLOAT GetAlpha(const TUnk7F18BD34 &a_rcElement)
{
    return (a_rcElement.m_uiColour & 0xFF) * (1.0f / 255.0f);
}

// The fade starts from the text's alpha if the other fade is running.
void AAutosaveManager::GetFade(TINT a_iIconState, TUnk7F0676F4 &a_rParams)
{
    switch (a_iIconState) {
    case ICONSTATE_FadeIn:
        a_rParams.m_iUnk0C = 1;
        a_rParams.m_iUnk18 = 0;
        a_rParams.m_fUnk00 = 1.0f;
        a_rParams.m_fUnk14 = 0.2f;
        a_rParams.m_fUnk04 = 0.0f;
        if (m_iIconState == ICONSTATE_FadeOut)
            a_rParams.m_fUnk10 = GetAlpha(m_oText);
        else
            a_rParams.m_fUnk10 = 0.0f;
        a_rParams.m_fUnk08 = 1.0f;
        break;
    case ICONSTATE_FadeOut:
        a_rParams.m_iUnk0C = 1;
        a_rParams.m_iUnk18 = 1;
        a_rParams.m_fUnk00 = 1.0f;
        a_rParams.m_fUnk14 = 0.5f;
        a_rParams.m_fUnk04 = 0.0f;
        if (m_iIconState == ICONSTATE_FadeIn)
            a_rParams.m_fUnk10 = GetAlpha(m_oText);
        else
            a_rParams.m_fUnk10 = 1.0f;
        a_rParams.m_fUnk08 = 0.0f;
        break;
    }
}

void AAutosaveManager::StartFade(TINT a_iIconState)
{
    if (a_iIconState == ICONSTATE_FadeIn)
        lbl_80135224->Unk7F0676B4()->AddChildTail(&m_oText);
    TUnk7F0676F4 oParams;
    GetFade(a_iIconState, oParams);
    m_oFade.Unk7F06A154(&m_oText);
    m_oFade.Unk7F06F410(&oParams, &m_oText);
    m_oFade.Unk7F06F528();
    m_oFade.Unk7F06F54C(TTRUE);
    m_iIconState = a_iIconState;
}

void AAutosaveManager::UpdateFade(TFLOAT a_fDeltaTime)
{
    m_oFade.Unk7F06F464(a_fDeltaTime);
    switch (m_iIconState) {
    case ICONSTATE_FadeIn:
        if (!m_oFade.IsPlaying())
            m_iIconState = ICONSTATE_Shown;
        break;
    case ICONSTATE_FadeOut:
        if (!m_oFade.IsPlaying()) {
            m_oText.RemoveSelf();
            m_oFade.Unk7F06F54C(TFALSE);
            m_iIconState = ICONSTATE_Hidden;
        }
        break;
    case ICONSTATE_Shown:
        break;
    }
}
