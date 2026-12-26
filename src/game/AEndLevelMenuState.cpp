// The end of a level.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/T2Locale.h"
#include "toshi/TMath.h"
#include "toshi/TMemory.h"
#include "toshi/TObject.h"
#include "toshi/TString8.h"
#include "toshi/TStringManager.h"
#include "game/AInputMap.h"
#include "game/ALocaleString.h"
#include "game/AAssetStreaming.h"
#include "game/ABaseMenuState.h"
#include "game/AEndLevelMenuState.h"
#include "game/APickupData.h"
#include "game/APickupManager.h"
#include "game/ARenderer.h"
#include "game/MainMenuStates.h"
#include "game/PoolBlocks.h"
#include "toshi/T2GUITextureSectionManager.h"
#include "game/AMenuBackground.h"
#include "game/APickupCount.h"
#include "game/AFindPicture.h"
#include "game/GUIHelpers.h"
#include "game/AButtonPromptBar.h"
#include "game/AButtonPromptManager.h"
#include "game/AGUIText.h"
#include "game/AGUIFrame.h"
#include "game/AGameEventManager.h"
#include "game/AInputManager2.h"
#include "game/AMusicManager.h"
#include "game/AGUIManager.h"
#include "game/APlayerManager.h"
#include "game/AMenuIDs.h"


// The players' faces.
static const TCHAR *s_aszFaces[] = {
    "spongeHappy",
    "dannyHappy",
    "patrickHappy",
    "sandyHappy",
    "samHappy",
    "timmyHappy",
};

TDEFINE_CLASS_NORUNTIME(AEndLevelMenuState, AGameState, 0x10000, 1);

AEndLevelMenuState::AEndLevelMenuState(const TString8 &a_rString)
    : m_strLevel(a_rString), m_iState(STATE_Loading), m_iToMainMenu(0)
{
    AInputManager2::ms_pSingleton->SetContext(AInputMap::CONTEXT_Menu);
    m_oInput.AddMapping(AInputMap::ACTION_Confirm, 0, -1.0f);
}

AEndLevelMenuState::~AEndLevelMenuState() {}

TBOOL AEndLevelMenuState::OnUpdate(TFLOAT a_fDeltaTime)
{
    m_oInput.Update(a_fDeltaTime);
    if (m_iState == STATE_Loading) {
        if (AAssetStreaming::ms_pSingleton->HasActiveJobs())
            return AGameState::OnUpdate(a_fDeltaTime);
        PlayEndLevelMusic();
        CreatePickups();
        m_iState = STATE_Pickups;
    }
    if (m_oInput.IsJustDown(1)) {
        if (m_iState != STATE_Pickups)
            return TTRUE;
        RemovePickups();
        m_iState = STATE_Finds;
        CreateFinds();
    }
    return AGameState::OnUpdate(a_fDeltaTime);
}

void AEndLevelMenuState::OnInsertion()
{
    AGUIManager *pGUI = AGUIManager::ms_pSingleton;
    pGUI->LoadLibrary(2);
    pGUI->LoadLibrary(4);
    pGUI->LoadLibrary(3);
    m_iState = STATE_Loading;

    TFLOAT fWidth;
    TFLOAT fHeight;
    pGUI->GetSafeArea()->GetDimensions(fWidth, fHeight);
    m_oRoot.T2GUIElement::SetDimensions(fWidth, fHeight);
    AGameState::OnInsertion();
}

void AEndLevelMenuState::PlayEndLevelMusic()
{
    if (AMusicManager::ms_pSingleton->m_iTrack != 0x1D) {
        AMusicManager::ms_pSingleton->StopAll();
        AMusicManager::ms_pSingleton->QueuePlay(0x1D, 1.0f, 30.0f);
    }
}

// The pickups that are counted.
enum { NUM_PICKUPS = 7 };
static const TINT s_aiPickups[NUM_PICKUPS] = { 4, 0, 10, 8, 2, 12, 6 };

void AEndLevelMenuState::CreatePickups()
{
    AGUIManagerData *pData = AGUIManager::ms_pSingleton->m_pData;
    m_pFrame = new (g_apPoolBlocks[0]) AGUIFrame(TFALSE, TFALSE, &AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame);
    m_pFrame->ShowFrame(TTRUE);
    m_pFrame->m_bUseSmallSections = TTRUE;
    m_pFrame->SetAnchors(T2GUIATTACHMENT_MIDDLECENTER, T2GUIATTACHMENT_MIDDLECENTER);
    m_pFrame->SetStyle(&AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame);
    m_pFrame->SetDimensions(pData->m_fEndLevelFrameSize, pData->m_fEndLevelFrameHeight);
    m_oRoot.AddChildTail(m_pFrame);

    m_pTitle = new (g_apPoolBlocks[0]) AGUIText(&AGUIManager::ms_pSingleton->m_pData->m_oTitleText);
    m_pTitle->ShowText(T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_PickupsFound), TTRUE);
    m_pTitle->SetAnchors(T2GUIATTACHMENT_TOPCENTER, T2GUIATTACHMENT_TOPCENTER);
    m_pFrame->m_pContent->AddChildTail(m_pTitle);

    AGameEventManager *pGame = AGameEventManager::ms_pSingleton;
    m_pLevelName = new (g_apPoolBlocks[0]) AGUIText(&AGUIManager::ms_pSingleton->m_pData->m_oTitleText);
    m_pLevelName->ShowText(pGame->GetLevelName(pGame->GetLevelIndex(m_strLevel)), TTRUE);
    m_pLevelName->SetAnchors(T2GUIATTACHMENT_TOPCENTER, T2GUIATTACHMENT_TOPCENTER);
    m_pLevelName->SetTransform(0.0f, m_pTitle->GetHeight() + pData->m_fEndLevelTitleGap, 0.0f);
    m_pFrame->m_pContent->AddChildTail(m_pLevelName);

    TINT iTotal1 = 0;
    TINT iTotal2 = 0;
    m_pFace1 = new (g_apPoolBlocks[0]) T2GUIRectangle();
    m_pFace1->SetMaterial(T2GUITextureSectionManager::GetTextureSection(s_aszFaces[APlayerManager::ms_pSingleton->GetPlayerAt(0)->m_iCharacter]), TTRUE);
    m_pFace1->SetAnchors(T2GUIATTACHMENT_MIDDLECENTER, T2GUIATTACHMENT_MIDDLECENTER);
    m_pName1 = new (g_apPoolBlocks[0]) AGUIText();
    m_pName1->ShowText(T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_PlayerOne), TTRUE);
    m_pName1->SetAnchors(T2GUIATTACHMENT_BOTTOMCENTER, T2GUIATTACHMENT_TOPCENTER);
    m_pBack1 = new (g_apPoolBlocks[0]) T2GUIRectangle();
    m_pBack1->SetMaterial(T2GUITextureSectionManager::GetTextureSection("faceBackground"), TTRUE);
    m_pBack1->SetColour(PackColour(pData->m_iEndLevelFaceRed / 255.0f, pData->m_iEndLevelFaceGreen / 255.0f, pData->m_iEndLevelFaceBlue / 255.0f, 1.0f));
    m_pBack1->SetAnchors(T2GUIATTACHMENT_TOPLEFT, T2GUIATTACHMENT_TOPRIGHT);
    m_pBack1->SetTransform(-pData->m_fEndLevelFaceOffset, 0.0f, 0.0f);
    m_pBack1->AddChildTail(m_pName1);
    m_pBack1->AddChildTail(m_pFace1);
    m_pPickups1 = new (g_apPoolBlocks[0]) APickupCountTable(NUM_PICKUPS, 1, TFALSE, 5.0f, 5.0f);
    m_pPickups1->SetAnchors(T2GUIATTACHMENT_MIDDLECENTER, T2GUIATTACHMENT_MIDDLECENTER);
    m_pPlayer1 = new (g_apPoolBlocks[0]) T2GUIRectangle();
    m_pPlayer1->SetDimensions(pData->m_fEndLevelPlayerSize, pData->m_fEndLevelPlayerHeight);
    m_pPlayer1->SetTransform(pData->m_fEndLevelPlayerPosition, pData->m_fEndLevelPlayerY, 0.0f);
    m_pPlayer1->SetAnchors(T2GUIATTACHMENT_TOPLEFT, T2GUIATTACHMENT_TOPLEFT);
    m_pPlayer1->SetColour(0);
    m_pPlayer1->AddChildTail(m_pPickups1);
    m_pPlayer1->AddChildTail(m_pBack1);
    m_pFrame->m_pContent->AddChildTail(m_pPlayer1);

    m_pFace2 = new (g_apPoolBlocks[0]) T2GUIRectangle();
    if (APlayerManager::ms_pSingleton->m_oPlayers.Size() > 1)
        m_pFace2->SetMaterial(T2GUITextureSectionManager::GetTextureSection(s_aszFaces[APlayerManager::ms_pSingleton->GetPlayerAt(1)->m_iCharacter]), TTRUE);
    m_pFace2->SetAnchors(T2GUIATTACHMENT_MIDDLECENTER, T2GUIATTACHMENT_MIDDLECENTER);
    m_pName2 = new (g_apPoolBlocks[0]) AGUIText();
    m_pName2->ShowText(T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_PlayerTwo), TTRUE);
    m_pName2->SetAnchors(T2GUIATTACHMENT_BOTTOMCENTER, T2GUIATTACHMENT_TOPCENTER);
    m_pBack2 = new (g_apPoolBlocks[0]) T2GUIRectangle();
    m_pBack2->SetMaterial(T2GUITextureSectionManager::GetTextureSection("faceBackground"), TTRUE);
    m_pBack2->SetColour(PackColour(pData->m_iEndLevelFaceRed / 255.0f, pData->m_iEndLevelFaceGreen / 255.0f, pData->m_iEndLevelFaceBlue / 255.0f, 1.0f));
    m_pBack2->SetAnchors(T2GUIATTACHMENT_TOPRIGHT, T2GUIATTACHMENT_TOPLEFT);
    m_pBack2->SetTransform(pData->m_fEndLevelFaceOffset, 0.0f, 0.0f);
    m_pBack2->FlipU();
    m_pBack2->AddChildTail(m_pName2);
    m_pBack2->AddChildTail(m_pFace2);
    m_pPickups2 = new (g_apPoolBlocks[0]) APickupCountTable(NUM_PICKUPS, 1, TFALSE, 5.0f, 5.0f);
    m_pPickups2->SetAnchors(T2GUIATTACHMENT_MIDDLECENTER, T2GUIATTACHMENT_MIDDLECENTER);
    m_pPlayer2 = new (g_apPoolBlocks[0]) T2GUIRectangle();
    m_pPlayer2->SetDimensions(pData->m_fEndLevelPlayerSize, pData->m_fEndLevelPlayerHeight);
    m_pPlayer2->SetTransform(-pData->m_fEndLevelPlayerPosition, pData->m_fEndLevelPlayerY, 0.0f);
    m_pPlayer2->SetAnchors(T2GUIATTACHMENT_TOPRIGHT, T2GUIATTACHMENT_TOPRIGHT);
    m_pPlayer2->SetColour(0);
    m_pPlayer2->AddChildTail(m_pBack2);
    m_pPlayer2->AddChildTail(m_pPickups2);
    m_pPlayer2->SetVisible(APlayerManager::ms_pSingleton->m_oPlayers.Size() > 1);
    m_pFrame->m_pContent->AddChildTail(m_pPlayer2);

    APickupManager *pPickups = APickupManager::ms_pSingleton;
    for (TINT i = 0; i < NUM_PICKUPS; i++) {
        TINT iPickup = s_aiPickups[i];
        if (APickupData::HasPickups(iPickup, pGame->GetLevelIndex(m_strLevel))) {
            TINT iCount1 = pPickups->GetLevelCount(iPickup, 0);
            TINT iCount2 = pPickups->GetLevelCount(iPickup, 1);
            iTotal1 += iCount1;
            m_pPickups1->AddCount(iPickup, 1);
            iTotal2 += iCount2;
            m_pPickups2->AddCount(iPickup, 2);
        }
    }

    m_pTotal = new (g_apPoolBlocks[0]) AGUIText();
    m_pTotal->ShowText(T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_Total), TTRUE);
    m_pTotal->SetAnchors(T2GUIATTACHMENT_BOTTOMLEFT, T2GUIATTACHMENT_BOTTOMRIGHT);
    m_pTotal->SetTransform(pData->m_fEndLevelPlayerPosition, 0.0f, 0.0f);
    m_pFrame->m_pContent->AddChildTail(m_pTotal);

    TStringManager::String16Format(m_awTotal1, 4, TS16_LITERAL("\000%\000d\000"), TMath::Min(999, iTotal1));
    m_pTotal1 = new (g_apPoolBlocks[0]) AGUIText(&AGUIManager::ms_pSingleton->m_pData->m_oTitleText);
    m_pTotal1->ShowText(m_awTotal1, TTRUE);
    m_pTotal1->SetAlign(T2GUIFont::ALIGN_Center);
    m_pTotal1->SetAnchors(T2GUIATTACHMENT_BOTTOMLEFT, T2GUIATTACHMENT_BOTTOMCENTER);
    m_pTotal1->SetTransform(pData->m_fEndLevelPlayerSize * 0.5f + pData->m_fEndLevelPlayerPosition, 0.0f, 0.0f);
    m_pFrame->m_pContent->AddChildTail(m_pTotal1);

    TStringManager::String16Format(m_awTotal2, 4, TS16_LITERAL("\000%\000d\000"), TMath::Min(999, iTotal2));
    m_pTotal2 = new (g_apPoolBlocks[0]) AGUIText(&AGUIManager::ms_pSingleton->m_pData->m_oTitleText);
    m_pTotal2->ShowText(m_awTotal2, TTRUE);
    m_pTotal2->SetAlign(T2GUIFont::ALIGN_Center);
    m_pTotal2->SetAnchors(T2GUIATTACHMENT_BOTTOMRIGHT, T2GUIATTACHMENT_BOTTOMCENTER);
    m_pTotal2->SetTransform(-(pData->m_fEndLevelPlayerSize * 0.5f + pData->m_fEndLevelPlayerPosition), 0.0f, 0.0f);
    m_pTotal2->SetVisible(APlayerManager::ms_pSingleton->m_oPlayers.Size() > 1);
    m_pFrame->m_pContent->AddChildTail(m_pTotal2);

    m_pPrompts = new (g_apPoolBlocks[0]) AButtonPromptBar();
    m_pPrompts->ShowPrompts(0);
    m_pPrompts->SetAnchors(T2GUIATTACHMENT_BOTTOMCENTER, T2GUIATTACHMENT_BOTTOMCENTER);
    m_pPrompts->SetTransform(0.0f, -AButtonPromptManager::ms_pSingleton->m_pData->m_fBottomMargin, 0.0f);
    m_oRoot.AddChildTail(m_pPrompts);
}

void AEndLevelMenuState::RemovePickups()
{
    {
        T2GUIElement *p = m_pTitle;
        p->RemoveSelf();
        delete m_pTitle;
    }

    {
        T2GUIElement *p = m_pLevelName;
        p->RemoveSelf();
        delete m_pLevelName;
    }

    {
        T2GUIElement *p = m_pFace1;
        p->RemoveSelf();
        delete m_pFace1;
    }

    {
        T2GUIElement *p = m_pName1;
        p->RemoveSelf();
        delete m_pName1;
    }

    {
        T2GUIElement *p = m_pBack1;
        p->RemoveSelf();
        delete m_pBack1;
    }

    {
        T2GUIElement *p = m_pPickups1;
        p->RemoveSelf();
        delete m_pPickups1;
    }

    {
        T2GUIElement *p = m_pPlayer1;
        p->RemoveSelf();
        delete m_pPlayer1;
    }

    {
        T2GUIElement *p = m_pFace2;
        p->RemoveSelf();
        delete m_pFace2;
    }

    {
        T2GUIElement *p = m_pName2;
        p->RemoveSelf();
        delete m_pName2;
    }

    {
        T2GUIElement *p = m_pBack2;
        p->RemoveSelf();
        delete m_pBack2;
    }

    {
        T2GUIElement *p = m_pPickups2;
        p->RemoveSelf();
        delete m_pPickups2;
    }

    {
        T2GUIElement *p = m_pPlayer2;
        p->RemoveSelf();
        delete m_pPlayer2;
    }

    {
        T2GUIElement *p = m_pTotal1;
        p->RemoveSelf();
        delete m_pTotal1;
    }

    {
        T2GUIElement *p = m_pTotal2;
        p->RemoveSelf();
        delete m_pTotal2;
    }

    {
        T2GUIElement *p = m_pTotal;
        p->RemoveSelf();
        delete m_pTotal;
    }

    {
        T2GUIElement *p = m_pFrame;
        p->RemoveSelf();
        delete m_pFrame;
    }

    {
        AButtonPromptBar *p = m_pPrompts;
        p->Dismiss();
        delete m_pPrompts;
    }
}

void AEndLevelMenuState::CreateFinds()
{
    AGUIManagerData *pData = AGUIManager::ms_pSingleton->m_pData;
    m_pFrame = new (g_apPoolBlocks[0]) AGUIFrame(TFALSE, TFALSE, &AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame);
    m_pFrame->ShowFrame(TTRUE);
    m_pFrame->m_bUseSmallSections = TTRUE;
    m_pFrame->SetAnchors(T2GUIATTACHMENT_MIDDLECENTER, T2GUIATTACHMENT_MIDDLECENTER);
    m_pFrame->SetStyle(&AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame);
    m_pFrame->SetDimensions(pData->m_fEndLevelFrameSize, pData->m_fEndLevelFrameHeight);
    m_oRoot.AddChildTail(m_pFrame);

    m_pTitle = new (g_apPoolBlocks[0]) AGUIText(&AGUIManager::ms_pSingleton->m_pData->m_oTitleText);
    m_pTitle->ShowText(T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_SalvageFound), TTRUE);
    m_pTitle->SetAnchors(T2GUIATTACHMENT_TOPCENTER, T2GUIATTACHMENT_TOPCENTER);
    m_pFrame->m_pContent->AddChildTail(m_pTitle);

    AGameEventManager *pGame = AGameEventManager::ms_pSingleton;
    m_pLevelName = new (g_apPoolBlocks[0]) AGUIText(&AGUIManager::ms_pSingleton->m_pData->m_oTitleText);
    m_pLevelName->ShowText(pGame->GetLevelName(pGame->GetLevelIndex(m_strLevel)), TTRUE);
    m_pLevelName->SetAnchors(T2GUIATTACHMENT_TOPCENTER, T2GUIATTACHMENT_TOPCENTER);
    m_pLevelName->SetTransform(0.0f, m_pTitle->GetHeight() + pData->m_fEndLevelTitleGap, 0.0f);
    m_pFrame->m_pContent->AddChildTail(m_pLevelName);

    AGameEventManager::Finds oFinds;
    pGame->GetFinds(m_strLevel, oFinds);
    TINT iNumFound = 0;
    for (TINT i = 0; i < oFinds.Size(); i++) {
        if (pGame->IsFound(oFinds.At(i)))
            iNumFound++;
    }
    TINT iNumFinds = oFinds.Size();
    if (iNumFinds > 4) {
        m_pFinds1 = new (g_apPoolBlocks[0]) AFindTable(m_strLevel, AFindTable::LAYOUT_Row, 0, 4, pData->m_fEndLevelFindGap, pData->m_fEndLevelFindColumnGap);
        m_pFinds1->Create();
        m_pFinds1->SetAnchors(T2GUIATTACHMENT_MIDDLECENTER, T2GUIATTACHMENT_BOTTOMCENTER);
        m_pFinds2 = new (g_apPoolBlocks[0]) AFindTable(m_strLevel, AFindTable::LAYOUT_Row, 4, 4, pData->m_fEndLevelFindGap, pData->m_fEndLevelFindColumnGap);
        m_pFinds2->Create();
        m_pFinds2->SetAnchors(T2GUIATTACHMENT_MIDDLECENTER, T2GUIATTACHMENT_TOPCENTER);
        m_pFrame->m_pContent->AddChildTail(m_pFinds1);
        m_pFrame->m_pContent->AddChildTail(m_pFinds2);
    } else {
        m_pFinds1 = new (g_apPoolBlocks[0]) AFindTable(m_strLevel, AFindTable::LAYOUT_Row, 0, 4, pData->m_fEndLevelFindGap, pData->m_fEndLevelFindColumnGap);
        m_pFinds1->Create();
        m_pFinds1->SetAnchors(T2GUIATTACHMENT_MIDDLECENTER, T2GUIATTACHMENT_MIDDLECENTER);
        m_pFrame->m_pContent->AddChildTail(m_pFinds1);
        m_pFinds2 = TNULL;
    }

    TStringManager::String16Format(m_awNumFound, 5, TS16_LITERAL("\000%\000d\000/\000%\000d\000"), iNumFound, iNumFinds);
    m_pNumFound = new (g_apPoolBlocks[0]) AGUIText(&AGUIManager::ms_pSingleton->m_pData->m_oTitleText);
    m_pNumFound->ShowText(m_awNumFound, TTRUE);
    m_pNumFound->SetAnchors(T2GUIATTACHMENT_BOTTOMCENTER, T2GUIATTACHMENT_BOTTOMCENTER);
    m_pFrame->m_pContent->AddChildTail(m_pNumFound);
    m_pTotal = new (g_apPoolBlocks[0]) AGUIText(&AGUIManager::ms_pSingleton->m_pData->m_oTitleText);
    m_pTotal->ShowText(T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_Total), TTRUE);
    m_pTotal->SetAnchors(T2GUIATTACHMENT_BOTTOMCENTER, T2GUIATTACHMENT_BOTTOMCENTER);
    m_pTotal->SetTransform(0.0f, -m_pNumFound->GetHeight(), 0.0f);
    m_pFrame->m_pContent->AddChildTail(m_pTotal);

    m_pPrompts = new (g_apPoolBlocks[0]) AButtonPromptBar();
    m_pPrompts->ShowPrompts(0);
    m_pPrompts->SetAnchors(T2GUIATTACHMENT_BOTTOMCENTER, T2GUIATTACHMENT_BOTTOMCENTER);
    m_pPrompts->SetTransform(0.0f, -AButtonPromptManager::ms_pSingleton->m_pData->m_fBottomMargin, 0.0f);
    m_oRoot.AddChildTail(m_pPrompts);
}

void AEndLevelMenuState::RemoveFinds()
{
    {
        T2GUIElement *p = m_pTitle;
        p->RemoveSelf();
        delete m_pTitle;
    }

    {
        T2GUIElement *p = m_pLevelName;
        p->RemoveSelf();
        delete m_pLevelName;
    }

    {
        T2GUIElement *p = m_pFinds1;
        p->RemoveSelf();
        delete m_pFinds1;
    }

    {
        T2GUIElement *p = m_pFinds2;
        if (p != TNULL) {
            p->RemoveSelf();
            delete m_pFinds2;
        }
    }

    {
        T2GUIElement *p = m_pNumFound;
        p->RemoveSelf();
        delete m_pNumFound;
    }

    {
        T2GUIElement *p = m_pTotal;
        p->RemoveSelf();
        delete m_pTotal;
    }

    {
        T2GUIElement *p = m_pFrame;
        p->RemoveSelf();
        delete m_pFrame;
    }

    m_pPrompts->Dismiss();
    delete m_pPrompts;
}

void AEndLevelMenuState::OnRemoval()
{
    AMusicManager::ms_pSingleton->StopAll();

    if (m_iState == STATE_Pickups)
        RemovePickups();
    else if (m_iState == STATE_Finds)
        RemoveFinds();

    AGUIManager::ms_pSingleton->UnloadLibrary(2);
    AGUIManager::ms_pSingleton->UnloadLibrary(3);
    AGUIManager::ms_pSingleton->UnloadLibrary(4);

    AGameEventManager *pMgr = AGameEventManager::ms_pSingleton;
    if (TSingleton<AMenuBackground>::ms_pSingleton->m_oEndLevel.m_iNext == 2) {
        ARenderer::ms_pSingleton->m_bSkipFrame = 1;
        pMgr->DoLastEvent();
        ARenderer::ms_pSingleton->m_bSkipFrame = 1;
    } else if (TSingleton<AMenuBackground>::ms_pSingleton->m_oEndLevel.m_iNext == 1) {
        ARenderer::ms_pSingleton->m_bSkipFrame = 1;
        pMgr->GoToBaseCamp();
        ARenderer::ms_pSingleton->m_bSkipFrame = 1;
    } else if (TSingleton<AMenuBackground>::ms_pSingleton->m_oEndLevel.m_iNext == 0) {
        AMainMenuState *pState = new (g_apPoolBlocks[0]) AMainMenuState();
        pState->Enter(MENU_Main);
    }

    TSingleton<AMenuBackground>::ms_pSingleton->SetEndLevel(0, 2);
    m_oRoot.RemoveSelf();
    AGameState::OnRemoval();
}

void AEndLevelMenuState::OnActivate()
{
    TSingleton<AMenuBackground>::ms_pSingleton->ShowForState(MENU_EndLevel);
    TSingleton<AMenuBackground>::ms_pSingleton->Show();
    AGUIManager::ms_pSingleton->GetSafeArea()->AddChildTail(&m_oRoot);
}

void AEndLevelMenuState::OnDeactivate()
{
    m_oRoot.RemoveSelf();
    TSingleton<AMenuBackground>::ms_pSingleton->Hide();
}

void AEndLevelMenuState::SetToMainMenu()
{
    m_iToMainMenu = 1;
    TSingleton<AMenuBackground>::ms_pSingleton->SetEndLevel(1, 0);
}
