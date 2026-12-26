// Unit 0x7F013A94-0x7F014BB4: ASoundDebugState, the sound test, and the
// element that shows the list of sounds.
#include <new>
#include "game/AInputMap.h"
#include "game/ABaseEntity.h"
#include "game/ACamera.h"
#include "game/ALight.h"
#include "game/AModelInstance.h"
#include "game/ASoundBank.h"
#include "game/ASoundListViewer.h"
#include "game/ASoundDebugState.h"
#include "game/ASoundManager.h"
#include "game/AVisibleEntity.h"
#include "game/GameWorld.h"
#include "game/SoundFunctions.h"
#include "toshi/T2GUIFont.h"
#include "game/AApplication.h"
#include "game/AMusicManager.h"
#include "game/ACameraManager.h"
#include "game/AGUIManager.h"
#include "toshi/TMath.h"
#include "toshi/TRenderName.h"
#include "toshi/TString16.h"
#include "toshi/TStringManager.h"
#include "game/AEntityModelComponent.h"
#include "game/AFontManager.h"


// The time since the sound test last made its texts.
TFLOAT g_fSoundTestTime = 0.0f;

// FMOD's memory now and at most, and what is used of the sound memory.
extern "C" void FSOUND_GetMemoryStats(TUINT *a_pCurrent, TUINT *a_pMax);
extern "C" void FMOD_GetAudioMemoryUsed(TINT *a_pUsed) __asm__("fn_7F1B1264");

void GetSoundMemoryStats(TINT &a_riCurrent, TINT &a_riMax);
TINT GetSoundMemoryLeft();
void LoadModelSounds();
// Whether the sounds of a model's animations are loaded.
void ASoundBreakpointComponent_LoadSounds(ASoundBreakpointComponent *a_pSounds) __asm__("LoadSounds__25ASoundBreakpointComponent");

// The linker left the constructor out; its console variable's name and two
// numbers are left (what the numbers were for is a guess).
static const TCHAR *UnkStripped0(ASoundListViewer *a_pList) TSTRIPPED;
static const TCHAR *UnkStripped0(ASoundListViewer *a_pList)
{
    a_pList->m_oList.GetTransform().SetTranslation(10.0f, 10.0f);
    return "show_sound_status";
}

static TFLOAT UnkStripped1() TSTRIPPED;
static TFLOAT UnkStripped1()
{
    return 10.0f;
}

ASoundListViewer::~ASoundListViewer()
{
    m_oList.RemoveSelf();
}

void GetSoundMemoryStats(TINT &a_riCurrent, TINT &a_riMax)
{
    TUINT uiCurrent;
    TUINT uiMax;
    FSOUND_GetMemoryStats(&uiCurrent, &uiMax);
    a_riCurrent = uiCurrent;
    a_riMax = uiMax;
}

TINT GetSoundMemoryLeft()
{
    TINT iUsed = -1;
    FMOD_GetAudioMemoryUsed(&iUsed);
    return iUsed - 250000;
}

void LoadModelSounds()
{
    T2DList<ABaseEntity> *pEntities = &AEntityFactory::ms_pSingleton->m_oEntities;
    for (T2DList<ABaseEntity>::Iterator it = pEntities->Begin(); it != pEntities->End(); ++it) {
        if (it->IsA(&AVisibleEntity::ms_oClass))
            ASoundBreakpointComponent_LoadSounds(it->GetModelComponent()->m_pModelInstance->m_pSoundBreakpoints);
    }

    AEnemyManager *pManager = AEnemyManager::ms_pSingleton;
    AEnemyManager::EnemyList *pSquad;
    for (TINT i = 0; i < 0x18; i++) {
        pSquad = pManager->GetActiveList(i);
        if (pManager->GetNumEnemies(i) > 0) {
            AEnemy *pEnemy = pManager->CreateEnemy(i, TVector4::VEC_ZERO, TVector4::VEC_POSX, 0, 1, 0, -1, 0, -1);
            ASoundBreakpointComponent_LoadSounds(pEnemy->GetModelComponent()->m_pModelInstance->m_pSoundBreakpoints);
            pManager->ReleaseEnemy(pEnemy);
        }
    }
    AEnemyManager::EnemyList::Iterator it = pSquad->Begin();
    AEnemyManager::EnemyList::Iterator itEnd = pSquad->End();
}

ASoundTestList::ASoundTestList()
    : m_iSelected(1), m_iSound(-1), m_bPlaying(TFALSE), m_iVoice(-1), m_iOldMask(0xB)
{
    m_fHeldTime = 0.0f;
    m_fStepTime = 0.0f;
    CreateRows();
}

ASoundTestList::~ASoundTestList()
{
    StopSound(m_iVoice, 0.0f);
    for (TINT i = 0; i < NUM_ROWS; i++)
        m_aRows[i].m_oText.RemoveSelf();
}

void ASoundTestList::CreateRows()
{
    AMusicManager::ms_pSingleton->QueueFadeOut(1.0f);
    AInputManager2 *pInput = AInputManager2::ms_pSingleton;
    m_iOldMask = pInput->m_iContext;
    pInput->SetContext(AInputMap::CONTEXT_Menu);

    TFLOAT fHeight = 0.0f;
    for (TINT i = 0; i < NUM_ROWS; i++) {
        m_aRows[i].m_oText.SetFont(g_pRekordFont, 0.0f);
        m_aRows[i].m_oText.m_fScale = 0.8f;
        m_aRows[i].m_oText.m_bDimensionsDirty = TTRUE;
        TStringManager::String16Copy(m_aRows[i].m_wszBuffer, TS16_LITERAL("\000N\000/\000A\000"), -1);
        m_aRows[i].m_oText.SetText(m_aRows[i].m_wszBuffer);
        m_aRows[i].m_oText.SetAnchors(T2GUIATTACHMENT_TOPRIGHT, T2GUIATTACHMENT_TOPRIGHT);
        m_aRows[i].m_oText.SetAlign(T2GUIFont::ALIGN_Right);
        m_aRows[i].m_oText.GetTransform().SetTranslation(-13.0f, i * 10.0f + 10.0f);
        m_aRows[i].m_oText.SetWidth(640.0f);
        fHeight += g_pRekordFont->GetTextHeightWrapped(m_aRows[i].m_wszBuffer, 640.0f, 0.8f);
        AddChildTail(&m_aRows[i].m_oText);
    }

    T2GUIElement *pThis = this;
    pThis->SetDimensions(640.0f, fHeight);
    SetAnchors(T2GUIATTACHMENT_TOPCENTER, T2GUIATTACHMENT_TOPCENTER);
    m_oButtons.AddMapping(AInputMap::ACTION_Up, 0, -1.0f);
    m_oButtons.AddMapping(AInputMap::ACTION_Down, 0, -1.0f);
    m_oButtons.AddMapping(AInputMap::ACTION_Left, 0, -1.0f);
    m_oButtons.AddMapping(AInputMap::ACTION_Right, 0, -1.0f);
    m_oButtons.AddMapping(AInputMap::ACTION_Confirm, 0, -1.0f);
}

void ASoundTestList::Tick(TFLOAT a_fDeltaTime)
{
    UpdateColours();
    HandleInput(a_fDeltaTime);
    g_fSoundTestTime += a_fDeltaTime;
    if (g_fSoundTestTime >= 0.5f) {
        g_fSoundTestTime -= 0.5f;
        TStringManager::String16Format(m_aRows[ROW_MEMORY].m_wszBuffer, 120, TS16_LITERAL("\000M\000e\000m\000o\000r\000y\000 \000L\000e\000f\000t\000 \000(\000K\000B\000)\000:\000 \000%\000.\0003\000f\000"), GetSoundMemoryLeft() * 0.001f);
        m_aRows[ROW_MEMORY].m_oText.SetText(m_aRows[ROW_MEMORY].m_wszBuffer);

        TString16 strName;
        TString16 strState;
        for (TINT i = 1; i <= 50; i++) {
            ASoundBank *pBank = ASoundBank::Find(i - 1);
            if (pBank) {
                strName = pBank->m_strName.m_pBuffer;
                strState = pBank->m_bLoaded ? "Loaded" : "UnLoaded";
                TStringManager::String16Format(m_aRows[i].m_wszBuffer, 120, TS16_LITERAL("\000W\000a\000v\000e\000B\000a\000n\000k\000:\000 \000%\000s\000 \000(\000%\000s\000)\000"), strName.GetString(), strState.GetString());
                m_aRows[i].m_oText.SetText(m_aRows[i].m_wszBuffer);
            }
        }

        TString16 strSound("Invalid Sound");
        if (m_iSound != -1)
            strSound = ASoundManager::ms_pSingleton->m_oData.GetName(m_iSound);
        TStringManager::String16Format(m_aRows[ROW_SOUND].m_wszBuffer, 120, TS16_LITERAL("\000S\000o\000u\000n\000d\000I\000d\000:\000 \000%\000d\000 \000(\000%\000s\000)\000"), m_iSound, strSound.GetString());
        m_aRows[ROW_SOUND].m_oText.SetText(m_aRows[ROW_SOUND].m_wszBuffer);

        TString16 strTest(m_iVoice == -1 ? "PUSH TO PLAY" : "PUSH TO STOP");
        TStringManager::String16Format(m_aRows[ROW_TEST].m_wszBuffer, 120, TS16_LITERAL("\000T\000e\000s\000t\000 \000S\000t\000a\000t\000u\000s\000:\000 \000%\000s\000"), strTest.GetString());
        m_aRows[ROW_TEST].m_oText.SetText(m_aRows[ROW_TEST].m_wszBuffer);
    }
    T2GUIElement::Tick(a_fDeltaTime);
}

void ASoundTestList::UpdateColours()
{
    for (TINT i = 1; i <= ROW_TEST; i++) {
        if (i != m_iSelected)
            m_aRows[i].m_oText.SetColour(0xFFFFFFFF);
        else
            m_aRows[i].m_oText.SetColour(0x00FF00FF);
    }
}

void ASoundTestList::HandleInput(TFLOAT a_fDeltaTime)
{
    m_oButtons.Update(a_fDeltaTime);
    if (m_oButtons.IsJustDown(2))
        m_iSelected--;
    if (m_oButtons.IsJustDown(3))
        m_iSelected++;
    TMath::Wrap(m_iSelected, 1, ROW_TEST);

    switch (m_iSelected) {
    case ROW_SOUND:
        if (!m_bPlaying) {
            ChangeValue(m_iSound, a_fDeltaTime);
            if (m_iSound != -1)
                TMath::Wrap(m_iSound, 0, ASoundManager::ms_pSingleton->m_oData.m_pSounds->m_iCount - 1);
        }
        break;
    case ROW_TEST:
        if (m_oButtons.IsJustDown(1) && m_iSound != -1) {
            if (!m_bPlaying) {
                ASoundData &rData = ASoundManager::ms_pSingleton->m_oData;
                m_bPlaying = TTRUE;
                if (m_iVoice == -1) {
                    const TCHAR *szName = rData.m_pSounds->m_pSounds[m_iSound].m_szName;
                    if (rData.IsPositional(m_iSound) == TTRUE) {
                        m_iVoice = PlaySoundAtPosition(szName, TSingleton<ACameraManager>::ms_pSingleton->GetCurrentCamera()->GetMatrix().GetTranslation(), -1, -1.0f);
                    } else {
                        switch (rData.GetCategory(m_iSound)) {
                        case ASoundData::CATEGORY_Music:
                            AMusicManager::ms_pSingleton->QueueFadeOut(1.0f);
                            m_iVoice = PlayMusic(szName);
                            break;
                        case ASoundData::CATEGORY_Speech:
                            m_iVoice = PlaySpeech(szName);
                            break;
                        case ASoundData::CATEGORY_Sound:
                        case ASoundData::CATEGORY_Sound3:
                            m_iVoice = PlaySound(szName, -1);
                            break;
                        }
                    }
                }
            } else if (m_iVoice != -1) {
                StopSound(m_iVoice, 0.0f);
                m_iVoice = -1;
                m_bPlaying = TFALSE;
            }
        }
        break;
    default:
        if (m_oButtons.IsJustDown(1)) {
            ASoundBank *pBank = ASoundBank::Find(m_iSelected - 1);
            if (pBank->m_bLoaded == TTRUE)
                pBank->UnloadSounds();
            else
                LoadBank(pBank);
        }
        break;
    }
}

void ASoundTestList::LoadBank(ASoundBank *a_pBank)
{
    a_pBank->LoadSounds(TNULL);
    do {
        a_pBank->UpdateLoad();
    } while (a_pBank->m_iLoading == 1);
}

void ASoundTestList::ChangeValue(TINT &a_riValue, TFLOAT a_fDeltaTime)
{
    TBOOL bStep = IsStepDue(a_fDeltaTime);
    AInputManager2 *pInput = AInputManager2::ms_pSingleton;
    if (pInput->GetButtonDown(AInputMap::ACTION_Right) == 1) {
        if (bStep == TTRUE) {
            if (m_fHeldTime >= 2.5f)
                a_riValue += 25;
            else if (m_fHeldTime >= 1.0f)
                a_riValue += 10;
            else
                a_riValue += 1;
        }
        m_fHeldTime += a_fDeltaTime;
    } else if (pInput->GetButtonDown(AInputMap::ACTION_Left) == 1) {
        if (bStep == TTRUE) {
            if (m_fHeldTime >= 2.5f)
                a_riValue -= 25;
            else if (m_fHeldTime >= 1.0f)
                a_riValue -= 10;
            else
                a_riValue -= 1;
        }
        m_fHeldTime += a_fDeltaTime;
    } else {
        m_fHeldTime = 0.0f;
    }
}

TBOOL ASoundTestList::IsStepDue(TFLOAT a_fDeltaTime)
{
    m_fStepTime += a_fDeltaTime;
    if (m_fStepTime > 0.1f) {
        m_fStepTime -= 0.1f;
        return TTRUE;
    }
    return TFALSE;
}

TDEFINE_CLASS(ASoundDebugState, AGameState, 0x10000, 4);

ASoundDebugState::ASoundDebugState()
    : m_iOldMask(0xB)
{
    m_iOldMask = m_oList.GetOldMask();
}

ASoundDebugState::~ASoundDebugState()
{
    AInputManager2::ms_pSingleton->SetContext(m_iOldMask);
}

TBOOL ASoundDebugState::OnUpdate(TFLOAT a_fDeltaTime)
{
    m_oButtons.Update(a_fDeltaTime);
    if (m_oButtons.IsJustDown(6))
        return TTRUE;
    return AGameState::OnUpdate(a_fDeltaTime);
}

void ASoundDebugState::OnInsertion()
{
    m_oButtons.AddMapping(AInputMap::ACTION_Pause, 0, -1.0f);
    AGUIManager::ms_pSingleton->GetSafeArea()->AddChildTail(&m_oList);
    AGameState::OnInsertion();
}

// The linker left this one out too.
static TFLOAT UnkStripped2() TSTRIPPED;
static TFLOAT UnkStripped2()
{
    return -1.0f;
}

void ASoundDebugState::OnRemoval()
{
    m_oList.RemoveSelf();
    g_oTheApp.SetPaused(0);
    AGameState::OnRemoval();
}

void ASoundDebugState::OnActivate()
{
    AInputManager2::ms_pSingleton->SetContext(AInputMap::CONTEXT_Menu);
    AGameState::OnActivate();
}

TINT T2GenericRedBlackTree::GetNumElements() const
{
    return m_iNumElements;
}
