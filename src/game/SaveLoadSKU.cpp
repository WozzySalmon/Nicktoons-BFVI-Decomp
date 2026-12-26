// Unit 0x7F0A83A0-0x7F0A8F68: SaveLoadSKU, the GameCube's save/load state
// (include/game/SaveLoadSKU.h), from Nicktoons Unite!'s.
#include <new>
#include "toshi/TRenderName.h"
#include "game/ALocaleString.h"
#include "game/SaveLoadSKU.h"
#include "game/SaveLoadJobs.h"
#include "game/AMenuBackground.h"
#include "game/ASaveFile.h"
#include "game/ATPLFile.h"
#include "game/GCStartTextState.h"
#include "game/AGUIManager.h"
#include "toshi/T2Locale.h"
#include "toshi/TFile.h"
#include "toshi/TMemory.h"
#include "toshi/TString8.h"
#include "toshi/TStringManager.h"
#include "toshi/TUtil.h"
#include "game/AMenuIDs.h"
#include "dolphin/card.h"


extern "C" {
// The memory-card library's set-up and the unmount of a slot (CARDInit and
// CARDUnmount).
void CARDInit();
TINT CARDUnmount(TINT a_iChannel);
}

TDEFINE_CLASS_NORUNTIME(SaveLoadSKU, SaveLoad, 0x10000, 1);

// Set by GCCheckCardState when another card than the last one was found.
TBOOL g_bCardChanged = TFALSE;
TBOOL g_bUnusedSaveLoadSKU = TFALSE;
SaveLoadSKU *SaveLoadSKU::ms_pSingleton = TNULL;
const TCHAR *SaveLoadSKU::ms_szFileName = "NToons06";
void *SaveLoadSKU::ms_pIcon = TNULL;
void *SaveLoadSKU::ms_pBanner = TNULL;

SaveLoadSKU::SaveLoadSKU(ASaveFile *a_pSaveData, TBOOL a_bUnused) : m_iMode(MODE_None), m_pJob(TNULL)
{
    m_fTextTime = 0.0f;
    m_iFileNo = -1;
    m_iCardResult = CARD_RESULT_NOCARD;
    m_iResult = RESULT_None;
    m_bUnmount = TFALSE;
    m_iCardSize = 0;
    m_iSectorSize = 0;
    m_iBytesFree = 0;
    m_iFilesFree = 0;
    m_pSaveData = a_pSaveData;
    ms_pSingleton = this;
    CARDInit();

    T2GUIElement *pRoot = AGUIManager::ms_pSingleton->GetSafeArea();
    TFLOAT fWidth, fHeight;
    pRoot->GetDimensions(fWidth, fHeight);
    m_fTextWidth = fWidth * 0.9f;
    m_oText.SetGroups(0x40);
    m_oText.SetTextStyle(&AGUIManager::ms_pSingleton->m_pData->m_oDefaultText);
    m_oText.Hide();
    m_oText.SetAnchors(T2GUIATTACHMENT_MIDDLECENTER, T2GUIATTACHMENT_MIDDLECENTER);
    pRoot->AddChildHead(&m_oText);
}

void SaveLoadSKU::LoadIcons()
{
    TUINT uiIconSize = 0;
    LoadFile("Data/Icons/icon.tpl", &ms_pIcon, &uiIconSize);
    TUINT uiBannerSize = 0;
    LoadFile("Data/Icons/banner.tpl", &ms_pBanner, &uiBannerSize);
}

void SaveLoadSKU::FreeIcons()
{
    TFree(ms_pBanner);
    TFree(ms_pIcon);
}

void SaveLoadSKU::LoadFile(const TCHAR *a_szFileName, void **a_ppData, TUINT *a_puiSize)
{
    TFile *pFile = TFile::Create(TString8(a_szFileName), TFILEMODE_READ);
    *a_puiSize = pFile->GetSize();
    *a_ppData = TMemalign(0x20, *a_puiSize);
    pFile->Read(*a_ppData, *a_puiSize);
    pFile->Destroy();
}

SaveLoadSKU::~SaveLoadSKU()
{
    ms_pSingleton = TNULL;
    m_oText.RemoveSelf();
}

void SaveLoadSKU::OnInsertion()
{
    AGameState::OnInsertion();
}

void SaveLoadSKU::OnRemoval()
{
    AGameState::OnRemoval();
}

void SaveLoadSKU::CancelJob()
{
    if (m_pJob) {
        m_pJob->Cancel();
        delete m_pJob;
        m_pJob = TNULL;
    }
    UnmountIfNeeded();
}

void SaveLoadSKU::StartLoad()
{
    m_iMode = MODE_Load;
    m_pJob = new GCStartTextState(ALocaleString::GC_MEMCARD_STARTUP_MESSAGE, 0, 5.0f, 30.0f);
}

void SaveLoadSKU::StartSettingsSave()
{
    FillFileHeader();
    m_pSaveData->ResetHeader();
    m_pSaveData->UpdateChecksum();
    m_iMode = MODE_SettingsSave;
    m_pJob = new GCCheckCardState();
}

void SaveLoadSKU::StartEndLevelSave()
{
    FillFileHeader();
    m_pSaveData->ResetHeader();
    m_pSaveData->UpdateChecksum();
    m_iMode = MODE_EndLevelSave;
    m_pJob = new GCCheckCardState();
}

void SaveLoadSKU::StartHeaderSave()
{
    FillFileHeader();
    m_pSaveData->ResetHeader();
    m_pSaveData->UpdateChecksum();
    m_iMode = MODE_HeaderSave;
    m_pJob = new GCCheckCardState();
}

void SaveLoadSKU::StartAutosave()
{
    FillFileHeader();
    m_pSaveData->ResetHeader();
    m_pSaveData->UpdateChecksum();
    m_iMode = MODE_Autosave;
    m_pJob = new GCCheckCardState();
}

void SaveLoadSKU::StartAutosaveCheck()
{
    m_iMode = MODE_AutosaveCheck;
    m_pJob = new GCCheckCardState();
}

void SaveLoadSKU::StartNewGameSave()
{
    FillFileHeader();
    m_pSaveData->ResetHeader();
    m_pSaveData->UpdateChecksum();
    m_iMode = MODE_NewGameSave;
    m_pJob = new GCCheckCardState();
}

void SaveLoadSKU::StartLoadGameLoad()
{
    m_iMode = MODE_LoadGameLoad;
    m_pJob = new GCCheckCardState();
}

void SaveLoadSKU::StartNewGameLoad()
{
    m_iMode = MODE_NewGameLoad;
    m_pJob = new GCCheckCardState();
}

void SaveLoadSKU::StartChangedCardLoad()
{
    m_iMode = MODE_ChangedCardLoad;
    m_pJob = new GCCheckCardState();
}

// TTRUE when the operation is over.
TBOOL SaveLoadSKU::OnUpdate(TFLOAT a_fDeltaTime)
{
    AGameState::OnUpdate(a_fDeltaTime);
    if (m_fTextTime > 0.0f) {
        if (m_oText.GetState() == AGUIMenu::STATE_Open)
            m_fTextTime -= a_fDeltaTime;
        if (m_fTextTime > 0.0f)
            return TFALSE;
        m_oText.Hide();
    }
    if (m_pJob) {
        m_pJob = m_pJob->Run(a_fDeltaTime);
        return TFALSE;
    }
    UnmountIfNeeded();
    return TTRUE;
}

void SaveLoadSKU::ShowText(const TWCHAR *a_wszText, TFLOAT a_fTime, TINT a_iAlign)
{
    if (!a_wszText) {
        m_oText.Hide();
        m_fTextTime = 0.0f;
        return;
    }
    m_oText.SetText(a_wszText);
    m_oText.Show();
    m_oText.SetState(2);
    m_oText.SetTextAlign(a_iAlign);
    m_fTextTime = a_fTime;
}

void SaveLoadSKU::FillFileHeader()
{
    TCHAR *pComment = (TCHAR *)m_pSaveData->m_pBuffer;
    TCHAR *pComment2 = pComment + 0x20;
    TWCHAR wszText[0x20];
    TWCHAR wszText2[0x20];
    TUtil::MemSet(pComment, 0, 0x20);
    TUtil::MemSet(pComment2, 0, 0x20);
    T2Locale::ms_pSingleton->GetString(wszText, 0x40, 0x1F6);
    TStringManager::StringUnicodeToChar(pComment, wszText, -1);
    T2Locale::ms_pSingleton->GetString(wszText2, 0x40, 0x1F7);
    TStringManager::StringUnicodeToChar(pComment2, wszText2, -1);
    ATPLFile oBanner;
    oBanner.m_pFile = ms_pBanner;
    void *pBannerData = oBanner.GetImageData(oBanner.GetImageHeader(0));
    TUtil::MemCopy(pComment + 0x40, pBannerData, 0x1800);
    ATPLFile oIcon;
    oIcon.m_pFile = ms_pIcon;
    void *pIconData = oIcon.GetImageData(oIcon.GetImageHeader(0));
    TUtil::MemCopy(pComment + 0x1840, pIconData, 0x800);
}

void SaveLoadSKU::OnActivate()
{
    AMenuBackground *pBackground = TSingleton<AMenuBackground>::ms_pSingleton;
    pBackground->ShowForState(MENU_SaveLoad);
    pBackground->Show();
    m_oText.Show();
    SaveLoad::OnActivate();
}

void SaveLoadSKU::OnDeactivate()
{
    TSingleton<AMenuBackground>::ms_pSingleton->Hide();
    m_oText.Hide();
    SaveLoad::OnDeactivate();
}

void SaveLoadSKU::UnmountIfNeeded()
{
    if (m_bUnmount) {
        m_iCardResult = CARDUnmount(0);
        m_bUnmount = TFALSE;
    }
}

void SaveLoadSKU::OnCardMounted(TINT a_iChannel, TINT a_iResult)
{
    switch (a_iResult) {
    case CARD_RESULT_READY:
    case CARD_RESULT_BROKEN:
    case CARD_RESULT_ENCODING:
        ms_pSingleton->m_bUnmount = TTRUE;
        break;
    }
}

void SaveLoadSKU::OnCardRemoved()
{
    ms_pSingleton->m_bUnmount = TFALSE;
}

void SaveLoadSKU::SetTextVisible(TBOOL a_bVisible)
{
    m_oText.T2GUIElement::SetVisible(a_bVisible);
}

void SaveLoadSKU::SetTextTime(TFLOAT a_fTime)
{
    m_fTextTime = a_fTime;
}
