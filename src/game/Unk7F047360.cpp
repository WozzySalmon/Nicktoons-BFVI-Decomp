// AAudioSettingsMenuState, the menu with the volumes and the subtitles, and
// InGameOptionsTrySavingState, which saves after that.
#include <new>
#include "toshi/TTextureNames.h"
#include "game/AApplication.h"
#include "game/AAudioSettingsMenuState.h"
#include "game/SaveLoadSKU.h"
#include "game/SoundFunctions.h"
#include "game/ARenderer.h"
#include "game/TUnk7F06ListItem.h"
#include "game/TUnk7F0A7C60.h"
#include "toshi/T2Locale.h"
#include "game/TUnk801350BC.h"
#include "game/TUnk80135224.h"
#include "game/TUnkStateMgr.h"


class InGameOptionsTrySavingState : public SaveLoadSKU {
    TDECLARE_CLASS();

public:
    InGameOptionsTrySavingState(AAudioSettingsMenuState *a_pMenu);
    virtual ~InGameOptionsTrySavingState() {}

    virtual void OnRemoval();

    AAudioSettingsMenuState *m_pMenu; // 0x2D4
};

TDEFINE_CLASS(AAudioSettingsMenuState, ABaseMenuState, 0x10000, 4);
TDEFINE_CLASS_NORUNTIME(InGameOptionsTrySavingState, SaveLoadSKU, 0x10000, 1);

InGameOptionsTrySavingState::InGameOptionsTrySavingState(AAudioSettingsMenuState *a_pMenu) : SaveLoadSKU(g_oTheApp.m_pUnk28, TTRUE)
{
    m_pMenu = a_pMenu;
}

void InGameOptionsTrySavingState::OnRemoval()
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

AAudioSettingsMenuState::AAudioSettingsMenuState()
{
    m_pModeItem = TNULL;
    m_pSubtitlesItem = TNULL;
    m_pVolumeItem1 = TNULL;
    m_pVolumeItem2 = TNULL;
    m_pVolumeItem3 = TNULL;
    m_iOldMode = 2;
    m_fOldVolume1 = 0.0f;
    m_fOldVolume2 = 0.0f;
    m_fOldVolume3 = 0.0f;
    m_iMarked = -1;
    m_fMusicTimer = -1.0f;
    m_iSaved = 0;
    KeepSettings();
}

AAudioSettingsMenuState::~AAudioSettingsMenuState() {}

void AAudioSettingsMenuState::OnInsertion()
{
    void *pTitle = T2Locale::ms_pSingleton->GetString(0x1f);
    void *pMode = T2Locale::ms_pSingleton->GetString(0x23);
    void *pSubtitles = T2Locale::ms_pSingleton->GetString(0x24);
    void *pVolume1 = T2Locale::ms_pSingleton->GetString(0x25);
    void *pVolume2 = T2Locale::ms_pSingleton->GetString(0x26);
    void *pVolume3 = T2Locale::ms_pSingleton->GetString(0x27);
    void *pMode0 = T2Locale::ms_pSingleton->GetString(0x3a);
    void *pMode1 = T2Locale::ms_pSingleton->GetString(0x3b);
    void *apSubtitles[3];
    apSubtitles[0] = T2Locale::ms_pSingleton->GetString(0x3d);
    apSubtitles[1] = T2Locale::ms_pSingleton->GetString(0x3e);
    apSubtitles[2] = T2Locale::ms_pSingleton->GetString(0x3f);

    m_oUnk2C.Unk7F06BA6C(pTitle, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk34);

    m_pModeItem = m_oUnk2C.Unk7F06BB7C(pMode, TTRUE, TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk1E4, TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk33C);
    m_pModeItem->Unk7F06E0A4(pMode0, TTRUE);
    m_pModeItem->Unk7F06E0A4(pMode1, TTRUE);
    TINT iMode = fn_7F015FEC();
    m_pModeItem->m_oUnk4BC.Unk7F06B25C(iMode);

    m_pSubtitlesItem = m_oUnk2C.Unk7F06BB7C(pSubtitles, TTRUE, TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk1E4, TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk33C);
    m_pSubtitlesItem->Unk7F06E0A4(apSubtitles[0], TTRUE);
    m_pSubtitlesItem->Unk7F06E0A4(apSubtitles[1], TTRUE);
    m_pSubtitlesItem->Unk7F06E0A4(apSubtitles[2], TTRUE);
    m_pSubtitlesItem->m_oUnk4BC.Unk7F06B25C(g_oTheApp.m_pUnk28->m_pUnkC->m_oUnk420.m_uiUnkF);

    m_pVolumeItem1 = m_oUnk2C.Unk7F06BAE8(pVolume1, TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk56C, TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk5C0, TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk33C);
    m_pVolumeItem1->m_oUnk4C0.SetValue(m_fOldVolume1);
    m_pVolumeItem1->SetSound(TFALSE);
    m_pVolumeItem2 = m_oUnk2C.Unk7F06BAE8(pVolume2, TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk56C, TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk5C0, TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk33C);
    m_pVolumeItem2->m_oUnk4C0.SetValue(m_fOldVolume2);
    m_pVolumeItem3 = m_oUnk2C.Unk7F06BAE8(pVolume3, TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk56C, TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk5C0, TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk33C);
    m_pVolumeItem3->m_oUnk4C0.SetValue(m_fOldVolume3);
    m_pVolumeItem3->SetSound(TFALSE);

    m_oUnk2C.Unk7F06C580(&TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk3EC, TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk580);
    m_oUnk2C.Unk7F06BD38(0);
    ABaseMenuState::OnInsertion();
}

void AAudioSettingsMenuState::OnRemoval()
{
    if (Unk7F045174() == 7) {
        TUnk801350BC *pAudio = TUnk801350BC::ms_pSingleton;
        if (!pAudio->IsPaused())
            pAudio->Unk7F0121C8(1, 1.0f, 0);
    }
    switch (m_iUnk159C) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
        Unk7F044DEC();
        break;
    default:
        Unk7F044DEC();
        RestoreSettings();
        break;
    }
    ABaseMenuState::OnRemoval();
}

TBOOL AAudioSettingsMenuState::OnUpdate(TFLOAT a_fDeltaTime)
{
    if (m_iSaved == 1)
        return TTRUE;

    TINT iMode = m_pModeItem->GetCurrent();
    if (fn_7F015FEC() != iMode)
        fn_7F015F7C(iMode);

    TINT iSubtitles = m_pSubtitlesItem->GetCurrent();
    TUnk7F0A7F4C &rSettings = g_oTheApp.m_pUnk28->m_pUnkC->m_oUnk420;
    if (rSettings.m_uiUnkF != iSubtitles)
        rSettings.Unk7F0A815C(iSubtitles);

    TFLOAT fVolume1 = m_pVolumeItem1->m_oUnk4C0.GetValue();
    TFLOAT fVolume2 = m_pVolumeItem2->m_oUnk4C0.GetValue();
    TFLOAT fVolume3 = m_pVolumeItem3->m_oUnk4C0.GetValue();
    if (fn_7F015E80() != fVolume1)
        fn_7F015B84(fVolume1);
    if (fn_7F015EA8() != fVolume2)
        fn_7F015BD8(fVolume2);
    if (fn_7F015EDC() != fVolume3) {
        fn_7F015C48(fVolume3);
        fn_7F015A64(5, 0, fVolume3, 0.0f);
    }

    if (Unk7F045174() == 7) {
        TINT iMarked = m_oUnk2C.GetUnk134();
        TUnk801350BC *pAudio = TUnk801350BC::ms_pSingleton;
        if (m_iMarked != iMarked) {
            m_iMarked = iMarked;
            if (iMarked == 2) {
                m_fMusicTimer = 0.0f;
            } else {
                m_fMusicTimer = -1.0f;
                pAudio->Unk7F0121C8(1, 0.0f, 0);
            }
        }
        if (m_fMusicTimer != -1.0f) {
            m_fMusicTimer += a_fDeltaTime;
            if (m_fMusicTimer > 0.5f) {
                pAudio->Unk7F0121C8(0, 1.0f, 0);
                m_fMusicTimer = -1.0f;
            }
        }
    }

    if (m_oUnk2C.Unk7F06CBE0() == 1)
        m_iUnk159C = m_oUnk2C.GetUnk140();
    if (m_iUnk159C > -1) {
        if (Unk7F045174() == 7)
            return TTRUE;
        m_oUnk2C.Hide();
        m_oUnk2C.Unk7F06BF5C(TFALSE);
        InGameOptionsTrySavingState *pState = new InGameOptionsTrySavingState(this);
        pState->Unk17();
        TUnkStateMgr::ms_pSingleton->PushState(pState);
        return TFALSE;
    }
    m_oUnk15A0.Unk7F008E50(a_fDeltaTime);
    if (m_iUnk15C0 == 0 && m_oUnk15A0.Unk7F0097D0(0) != 0) {
        m_oUnk2C.Unk7F06C534();
        return TTRUE;
    }
    return AGameState::OnUpdate(a_fDeltaTime);
}

void AAudioSettingsMenuState::OnSaved(TBOOL a_bDone)
{
    m_oUnk2C.Show();
    m_oUnk2C.Unk7F06BF5C(TTRUE);
    if (a_bDone == TTRUE) {
        ARenderer::ms_pSingleton->m_bSkipFrame = a_bDone;
        m_iSaved = a_bDone;
    } else {
        m_iSaved = 0;
        m_iUnk159C = -1;
        m_oUnk2C.Unk7F06B808();
    }
}

void AAudioSettingsMenuState::KeepSettings()
{
    m_iOldMode = fn_7F015FEC();
    m_uiOldSubtitles = g_oTheApp.m_pUnk28->m_pUnkC->m_oUnk420.m_uiUnkF;
    m_fOldVolume1 = fn_7F015E80();
    m_fOldVolume2 = fn_7F015EA8();
    m_fOldVolume3 = fn_7F015EDC();
}

void AAudioSettingsMenuState::RestoreSettings()
{
    fn_7F015F7C(m_iOldMode);
    g_oTheApp.m_pUnk28->m_pUnkC->m_oUnk420.Unk7F0A815C(m_uiOldSubtitles);
    fn_7F015B84(m_fOldVolume1);
    fn_7F015BD8(m_fOldVolume2);
    fn_7F015C48(m_fOldVolume3);
}
