// The trophies that have been won.
#include <new>
#include "toshi/T2Locale.h"
#include "toshi/TMath.h"
#include "toshi/TMemory.h"
#include "toshi/TObject.h"
#include "game/AInputMap.h"
#include "game/ALocaleString.h"
#include "game/AApplication.h"
#include "game/ATrophyViewerState.h"
#include "game/GUICommon.h"
#include "game/PoolBlocks.h"
#include "game/SoundFunctions.h"
#include "toshi/T2GUITextureSectionManager.h"
#include "game/AMenuBackground.h"
#include "game/ATrophyBonusLevels.h"
#include "game/ATrophyLevels.h"
#include "game/ATrophyMedals.h"
#include "game/AButtonPrompt.h"
#include "game/AGUIPicture.h"
#include "game/AGUIText.h"
#include "game/AGUIFrame.h"
#include "game/AInputManager2.h"
#include "game/AMusicManager.h"
#include "game/AGUIManager.h"
#include "game/AMenuIDs.h"

void SetRenderMask(TINT a_iValue) __asm__("SetRenderMask__Fi");
TFLOAT sinf(TFLOAT a_fValue) __asm__("sinf"); // the sine

TDEFINE_CLASS(ATrophyViewerState, AGameState, 0x10000, 4);

ATrophyViewerState::ATrophyViewerState()
    : m_fPulse(0.0f)
{
    m_aPages[0].m_iTitle = ALocaleString::MENU_MedalsEarned;
    m_aPages[0].m_bCanPlay = TFALSE;
    m_aPages[1].m_iTitle = ALocaleString::MENU_LevelAchievements;
    m_aPages[1].m_bCanPlay = TFALSE;
    m_aPages[2].m_iTitle = ALocaleString::MENU_BonusTitle;
    m_aPages[2].m_bCanPlay = TFALSE;
    m_aPages[3].m_iTitle = ALocaleString::MENU_BonusCostumes;
    m_aPages[3].m_bCanPlay = TFALSE;
    AMusicManager::ms_pSingleton->SavePosition(TFALSE, -1);
}

ATrophyViewerState::~ATrophyViewerState()
{
    for (TINT i = 0; i < NUM_PAGES; i++)
        delete m_aPages[i].m_pElement;
}

void ATrophyViewerState::OnInsertion()
{
    AMusicManager *pMusic = AMusicManager::ms_pSingleton;
    pMusic->StopAll();
    pMusic->QueuePlay(0x1D, 1.0f, 30.0f);
    AInputManager2::ms_pSingleton->SetContext(AInputMap::CONTEXT_Menu);
    m_oInput.AddMapping(AInputMap::ACTION_Back, TFALSE, -1.0f);
    m_oInput.AddMapping(AInputMap::ACTION_NextPage, TFALSE, -1.0f);
    m_oInput.AddMapping(AInputMap::ACTION_PreviousPage, TFALSE, -1.0f);
    TINT iGroups = g_iRenderMask & ~1;
    iGroups &= ~8;
    SetRenderMask(iGroups);
    TFLOAT fScreenWidth, fScreenHeight;
    AGUIManager::ms_pSingleton->GetSafeArea()->GetDimensions(fScreenWidth, fScreenHeight);

    m_pFrame = new (g_apPoolBlocks[0]) AGUIFrame(TFALSE, TFALSE, &AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame);
    m_pFrame->ShowFrame(TTRUE);
    m_pFrame->m_bUseSmallSections = TTRUE;
    m_pFrame->SetAnchors(T2GUIATTACHMENT_TOPCENTER, T2GUIATTACHMENT_TOPCENTER);
    m_pFrame->SetStyle(&AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame);
    m_pFrame->SetTransform(0.0f, 10.0f, 0.0f);
    m_pFrame->SetDimensions(610.0f, 410.0f);
    m_pFrame->m_bClipContent = TTRUE;

    m_pTitle = new (g_apPoolBlocks[0]) AGUIText(&AGUIManager::ms_pSingleton->m_pData->m_oTitleText);
    m_pTitle->ShowText(T2Locale::ms_pSingleton->GetString(m_aPages[0].m_iTitle), TTRUE);
    m_pTitle->SetWidth(610.0f);
    m_pTitle->SetAlign(T2GUIFont::ALIGN_Center);
    m_pTitle->SetAnchors(T2GUIATTACHMENT_TOPCENTER, T2GUIATTACHMENT_TOPCENTER);
    m_pFrame->m_pContent->AddChildTail(m_pTitle);

    m_pPrompts = new (g_apPoolBlocks[0]) T2GUIRectangle();
    m_pBack = new (g_apPoolBlocks[0]) AButtonPrompt(AInputMap::CONTEXT_Menu, AInputMap::ACTION_Back, T2Locale::ms_pSingleton->GetString(ALocaleString::ButtonPrompt_Exit));
    m_pBack->SetAnchors(T2GUIATTACHMENT_MIDDLELEFT, T2GUIATTACHMENT_MIDDLELEFT);
    TFLOAT fX = m_pBack->GetWidth() + 30.0f;
    m_pPlay = new (g_apPoolBlocks[0]) AButtonPrompt(AInputMap::CONTEXT_Menu, AInputMap::ACTION_Confirm, T2Locale::ms_pSingleton->GetString(ALocaleString::ButtonPrompt_PlayLevelNoQuestionMark));
    m_pPlay->SetAnchors(T2GUIATTACHMENT_MIDDLELEFT, T2GUIATTACHMENT_MIDDLELEFT);
    m_pPlay->SetTransform(fX, 0.0f, 0.0f);
    fX += m_pPlay->GetWidth() + 30.0f;
    m_pMove = new (g_apPoolBlocks[0]) AButtonPrompt(AInputMap::CONTEXT_Menu, AInputMap::ACTION_Move, T2Locale::ms_pSingleton->GetString(ALocaleString::ButtonPrompt_Select));
    m_pMove->SetAnchors(T2GUIATTACHMENT_MIDDLELEFT, T2GUIATTACHMENT_MIDDLELEFT);
    m_pMove->SetTransform(fX, 0.0f, 0.0f);
    fX += m_pMove->GetWidth();
    m_pPrompts->SetDimensions(fX, TMath::Max(m_pBack->GetHeight(), m_pPlay->GetHeight(), m_pMove->GetHeight()));
    m_pPrompts->AddChildTail(m_pBack);
    m_pPrompts->AddChildTail(m_pPlay);
    m_pPrompts->AddChildTail(m_pMove);
    m_pPrompts->SetAnchors(T2GUIATTACHMENT_BOTTOMCENTER, T2GUIATTACHMENT_BOTTOMCENTER);
    m_pPrompts->SetTransform(0.0f, -5.0f, 0.0f);
    m_pPrompts->SetAlpha(0.0f);

    TFLOAT fMargin = (fScreenWidth - 610.0f) * 0.5f;
    m_pLeftArrow = new (g_apPoolBlocks[0]) AGUIPolygon();
    m_pLeftArrow->CreateBuffers(4);
    T2GUITextureSection *pSection = T2GUITextureSectionManager::GetTextureSection("Scroll_Left");
    m_pLeftArrow->SetMaterial(pSection->m_pMaterial);
    TFLOAT afHalf[2];
    afHalf[0] = pSection->GetWidth() * 0.5f;
    afHalf[1] = pSection->GetHeight() * 0.5f;
    TVector2 *pPointsLeft = m_pLeftArrow->GetPoints();
    pPointsLeft[0].Set(-afHalf[0], -afHalf[1]);
    pPointsLeft[1].Set(afHalf[0], -afHalf[1]);
    pPointsLeft[2].Set(-afHalf[0], afHalf[1]);
    pPointsLeft[3].Set(afHalf[0], afHalf[1]);
    TVector2 *pUVsLeft = m_pLeftArrow->m_pUVs;
    pUVsLeft[0].Set(pSection->m_afUV[0], pSection->m_afUV[1]);
    pUVsLeft[1].Set(pSection->m_afUV[2], pSection->m_afUV[3]);
    pUVsLeft[2].Set(pSection->m_afUV[6], pSection->m_afUV[7]);
    pUVsLeft[3].Set(pSection->m_afUV[4], pSection->m_afUV[5]);
    m_pLeftArrow->SetAnchors(T2GUIATTACHMENT_BOTTOMLEFT, T2GUIATTACHMENT_BOTTOMLEFT);
    m_pLeftArrow->SetTransform(fMargin, -5.0f, 0.0f);
    m_pLeftText = new (g_apPoolBlocks[0]) AGUIText();
    m_pLeftText->ShowText(T2Locale::ms_pSingleton->GetString(ALocaleString::ControllerInput_button_shoulder_left_1), TTRUE);
    m_pLeftText->SetAnchors(T2GUIATTACHMENT_BOTTOMLEFT, T2GUIATTACHMENT_BOTTOMLEFT);
    TFLOAT fTextX = fMargin + 20.0f;
    m_pLeftText->SetTransform(fTextX + pSection->GetWidth(), -5.0f, 0.0f);

    m_pRightArrow = new (g_apPoolBlocks[0]) AGUIPolygon();
    m_pRightArrow->CreateBuffers(4);
    pSection = T2GUITextureSectionManager::GetTextureSection("Scroll_Right");
    m_pRightArrow->SetMaterial(pSection->m_pMaterial);
    afHalf[0] = pSection->GetWidth() * 0.5f;
    afHalf[1] = pSection->GetHeight() * 0.5f;
    TVector2 *pPointsRight = m_pRightArrow->GetPoints();
    pPointsRight[0].Set(-afHalf[0], -afHalf[1]);
    pPointsRight[1].Set(afHalf[0], -afHalf[1]);
    pPointsRight[2].Set(-afHalf[0], afHalf[1]);
    pPointsRight[3].Set(afHalf[0], afHalf[1]);
    TVector2 *pUVsRight = m_pRightArrow->m_pUVs;
    pUVsRight[0].Set(pSection->m_afUV[0], pSection->m_afUV[1]);
    pUVsRight[1].Set(pSection->m_afUV[2], pSection->m_afUV[3]);
    pUVsRight[2].Set(pSection->m_afUV[6], pSection->m_afUV[7]);
    pUVsRight[3].Set(pSection->m_afUV[4], pSection->m_afUV[5]);
    m_pRightArrow->SetAnchors(T2GUIATTACHMENT_BOTTOMRIGHT, T2GUIATTACHMENT_BOTTOMRIGHT);
    m_pRightArrow->SetTransform(-fMargin, -5.0f, 0.0f);
    m_pRightText = new (g_apPoolBlocks[0]) AGUIText();
    m_pRightText->ShowText(T2Locale::ms_pSingleton->GetString(ALocaleString::ControllerInput_button_shoulder_right_1), TTRUE);
    m_pRightText->SetAnchors(T2GUIATTACHMENT_BOTTOMRIGHT, T2GUIATTACHMENT_BOTTOMRIGHT);
    fTextX += pSection->GetWidth();
    m_pRightText->SetTransform(-fTextX, -5.0f, 0.0f);

    TFLOAT fTop = m_pTitle->GetHeight() + 5.0f;
    TFLOAT fCornerWidth, fCornerHeight;
    m_pFrame->GetCornerSize(fCornerWidth, fCornerHeight);
    TFLOAT fPageWidth = 610.0f - fCornerWidth * 2.0f;
    TFLOAT fPageHeight = 410.0f - fCornerHeight * 2.0f - fTop;
    TFLOAT fContentWidth, fContentHeight;
    m_pFrame->m_pContent->GetDimensions(fContentWidth, fContentHeight);
    m_aPages[0].m_pElement = new (g_apPoolBlocks[0]) ATrophyMedals(fPageWidth, fPageHeight);
    m_aPages[1].m_pElement = new (g_apPoolBlocks[0]) ATrophyLevels(fPageWidth, fPageHeight, &m_aPages[1].m_bCanPlay);
    m_aPages[2].m_pElement = new (g_apPoolBlocks[0]) ATrophyBonusLevels(fContentWidth, fContentHeight, &m_aPages[2].m_bCanPlay);
    m_aPages[3].m_pElement = new (g_apPoolBlocks[0]) ATrophyCostumes(fContentWidth, fContentHeight);
    m_fTime = 0.0f;
    m_iPage = 0;
    m_iOldPage = 0;
    m_iState = STATE_Still;
    for (TINT i = 0; i < NUM_PAGES; i++) {
        m_aPages[i].m_pElement->SetVisible(i == 0);
        m_pPlay->SetVisible(m_aPages[i].m_bCanPlay);
        m_aPages[i].m_pElement->SetAnchors(T2GUIATTACHMENT_MIDDLECENTER, T2GUIATTACHMENT_MIDDLECENTER);
        m_aPages[i].m_pElement->SetTransform(0.0f, fTop, 0.0f);
        m_aPages[i].m_pElement->SetDimensions(fPageWidth, fPageHeight);
    }

    TFLOAT fRootWidth, fRootHeight;
    AGUIManager::ms_pSingleton->GetSafeArea()->GetDimensions(fRootWidth, fRootHeight);
    m_oRoot.SetDimensions(fRootWidth, fRootHeight);
    m_oRoot.AddChildTail(m_pFrame);
    m_oRoot.AddChildTail(m_pPrompts);
    m_oRoot.AddChildTail(m_pLeftArrow);
    m_oRoot.AddChildTail(m_pLeftText);
    m_oRoot.AddChildTail(m_pRightArrow);
    m_oRoot.AddChildTail(m_pRightText);
    for (TINT i = 0; i < NUM_PAGES; i++)
        m_pFrame->m_pContent->AddChildTail(m_aPages[i].m_pElement);
    AGameState::OnInsertion();
}

void ATrophyViewerState::OnActivate()
{
    TSingleton<AMenuBackground>::ms_pSingleton->ShowForState(MENU_TrophyViewer);
    TSingleton<AMenuBackground>::ms_pSingleton->Show();
    m_oInput.ResetJustDown();
    m_aPages[m_iPage].m_pElement->SetVisible(TTRUE);
    AGUIManager::ms_pSingleton->GetSafeArea()->AddChildTail(&m_oRoot);
    AGameState::OnActivate();
}

void ATrophyViewerState::OnDeactivate()
{
    TSingleton<AMenuBackground>::ms_pSingleton->Hide();
    m_aPages[m_iPage].m_pElement->SetVisible(TFALSE);
    m_oRoot.RemoveSelf();
    AGameState::OnDeactivate();
}

TBOOL ATrophyViewerState::OnUpdate(TFLOAT a_fDeltaTime)
{
    m_oInput.Update(a_fDeltaTime);
    if (m_iState == STATE_Still) {
        if (m_oInput.IsJustDown(0))
            return TTRUE;
        if (m_oInput.IsJustDown(8) || m_oInput.IsJustDown(9)) {
            TINT iPage = m_iPage;
            m_iOldPage = iPage;
            m_fTime = 0.0f;
            m_iPage = m_oInput.IsJustDown(8) ? iPage + 1 : iPage - 1;
            m_iState = m_oInput.IsJustDown(8) ? STATE_FromRight : STATE_FromLeft;
            TMath::Wrap(m_iPage, 0, NUM_PAGES - 1);
            m_aPages[m_iPage].m_pElement->SetVisible(TTRUE);
            PlaySound(7, -1);
        }
        m_pPlay->SetVisible(m_aPages[m_iPage].m_bCanPlay);
    } else {
        m_fTime += a_fDeltaTime;
        if (m_fTime > 0.15f) {
            m_pTitle->SetAlpha(1.0f);
            m_aPages[m_iPage].m_pElement->SetTransform(0.0f, m_pTitle->GetHeight() + 5.0f, 0.0f);
            m_aPages[m_iOldPage].m_pElement->SetVisible(TFALSE);
            m_iState = STATE_Still;
        } else {
            if (m_fTime > 0.075f) {
                m_pTitle->ShowText(T2Locale::ms_pSingleton->GetString(m_aPages[m_iPage].m_iTitle), TFALSE);
                m_pTitle->SetAlpha((m_fTime - 0.075f) / 0.075f);
            } else {
                m_pTitle->SetAlpha(1.0f - m_fTime / 0.075f);
            }
            TFLOAT fProgress = m_fTime / 0.15f;
            TFLOAT fLeft = 1.0f - fProgress;
            TFLOAT fWidth = m_pFrame->m_pContent->GetWidth();
            TFLOAT fY = m_pTitle->GetHeight() + 5.0f;
            if (m_iState == STATE_FromLeft) {
                m_aPages[m_iPage].m_pElement->SetTransform(-(fWidth * fLeft), fY, 0.0f);
                m_aPages[m_iOldPage].m_pElement->SetTransform(fWidth * fProgress, fY, 0.0f);
            } else {
                m_aPages[m_iPage].m_pElement->SetTransform(fWidth * fLeft, fY, 0.0f);
                m_aPages[m_iOldPage].m_pElement->SetTransform(-(fWidth * fProgress), fY, 0.0f);
            }
        }
    }

    m_fPulse += a_fDeltaTime * 4.0f;
    TMath::NormaliseAngle(m_fPulse);
    const TFLOAT fPulse = 0.05f;
    TFLOAT fScale = fPulse * (sinf(m_fPulse) + 1.0f) + 1.0f;
    m_pLeftArrow->m_oTransform.m_aVectors[0].Set(fScale, 0.0f);
    m_pLeftArrow->m_oTransform.m_aVectors[1].Set(0.0f, fScale);
    m_pRightArrow->m_oTransform.m_aVectors[0].Set(fScale, 0.0f);
    m_pRightArrow->m_oTransform.m_aVectors[1].Set(0.0f, fScale);
    return AGameState::OnUpdate(a_fDeltaTime);
}

void ATrophyViewerState::OnRemoval()
{
    AMusicManager::ms_pSingleton->StopAll();
    AMusicManager::ms_pSingleton->ResumeSaved(5.0f);

    for (TINT i = 0; i < 4; i++) {
        T2GUIElement *p = m_aPages[i].m_pElement;
        p->RemoveSelf();
    }

    {
        T2GUIElement *p = m_pTitle;
        p->RemoveSelf();
        delete m_pTitle;
        m_pTitle = TNULL;
    }

    {
        T2GUIElement *p = m_pFrame;
        p->RemoveSelf();
        delete m_pFrame;
        m_pFrame = TNULL;
    }

    {
        T2GUIElement *p = m_pPlay;
        p->RemoveSelf();
        delete m_pPlay;
    }

    {
        T2GUIElement *p = m_pMove;
        p->RemoveSelf();
        delete m_pMove;
    }

    {
        T2GUIElement *p = m_pBack;
        p->RemoveSelf();
        delete m_pBack;
    }

    {
        T2GUIElement *p = m_pPrompts;
        p->RemoveSelf();
        delete m_pPrompts;
    }

    {
        T2GUIElement *p = m_pLeftText;
        p->RemoveSelf();
        delete m_pLeftText;
    }

    {
        T2GUIElement *p = m_pLeftArrow;
        p->RemoveSelf();
        delete m_pLeftArrow;
    }

    {
        T2GUIElement *p = m_pRightText;
        p->RemoveSelf();
        delete m_pRightText;
    }

    {
        T2GUIElement *p = m_pLeftArrow;
        p->RemoveSelf();
        delete m_pRightArrow;
    }

    g_oTheApp.SetPaused(TFALSE);
    SetRenderMask(g_iRenderMask | 9);
    AInputManager2::ms_pSingleton->m_oActiveDevice = AInputDeviceHandle();
    AGameState::OnRemoval();
}
