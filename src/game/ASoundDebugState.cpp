// Unit 0x7F013A94-0x7F014BB4: ASoundDebugState, the sound test, and the
// element that shows the list of sounds.
#include <new>
#include "game/ABaseEntity.h"
#include "game/ACamera.h"
#include "game/ALight.h"
#include "game/AModelInstance.h"
#include "game/ASoundBank.h"
#include "game/TUnk7F013A94.h"
#include "game/ASoundDebugState.h"
#include "game/ASoundManager.h"
#include "game/AVisibleEntity.h"
#include "game/GameWorld.h"
#include "game/SoundFunctions.h"
#include "game/T2GUIFont.h"
#include "game/TUnk7F004000.h"
#include "game/TUnk801350BC.h"
#include "game/TUnk80135134.h"
#include "game/TUnk80135224.h"
#include "toshi/TMath.h"
#include "toshi/TRenderName.h"
#include "toshi/TString16.h"
#include "toshi/TStringManager.h"

extern TUnk80135098 *lbl_80135098 __asm__("lbl_80135098");
extern TUnk80135224 *lbl_80135224 __asm__("lbl_80135224");
extern T2GUIFont *lbl_80135214 __asm__("lbl_80135214");
extern TUnk7F004000 lbl_800AD55C __asm__("lbl_800AD55C");

// The time since the sound test last made its texts.
extern TFLOAT lbl_801350CC __asm__("lbl_801350CC");

// FMOD's memory now and at most, and what is used of the sound memory.
extern "C" void fn_7F1AAAE0(TUINT *a_pCurrent, TUINT *a_pMax);
extern "C" void fn_7F1B1264(TINT *a_pUsed);

void fn_7F013B08(TINT &a_riCurrent, TINT &a_riMax) __asm__("fn_7F013B08");
TINT fn_7F013B50() __asm__("fn_7F013B50");
void fn_7F013B88() __asm__("fn_7F013B88");
// Whether the sounds of a model's animations are loaded.
void fn_7F027BC0(TUnk7F027CFC *a_pSounds) __asm__("fn_7F027BC0");

// The linker left the constructor out; its console variable's name and two
// numbers are left (what the numbers were for is a guess).
static const TCHAR *UnkStripped0(TUnk7F013A94 *a_pList) TSTRIPPED;
static const TCHAR *UnkStripped0(TUnk7F013A94 *a_pList)
{
    a_pList->m_oList.GetTransform().SetTranslation(10.0f, 10.0f);
    return "show_sound_status";
}

static TFLOAT UnkStripped1() TSTRIPPED;
static TFLOAT UnkStripped1()
{
    return 10.0f;
}

TUnk7F013A94::~TUnk7F013A94()
{
    m_oList.RemoveSelf();
}

void fn_7F013B08(TINT &a_riCurrent, TINT &a_riMax)
{
    TUINT uiCurrent;
    TUINT uiMax;
    fn_7F1AAAE0(&uiCurrent, &uiMax);
    a_riCurrent = uiCurrent;
    a_riMax = uiMax;
}

TINT fn_7F013B50()
{
    TINT iUsed = -1;
    fn_7F1B1264(&iUsed);
    return iUsed - 250000;
}

void fn_7F013B88()
{
    T2DList<ABaseEntity> *pEntities = &lbl_8013552C->m_oEntities;
    for (T2DList<ABaseEntity>::Iterator it = pEntities->Begin(); it != pEntities->End(); ++it) {
        if (it->IsA(&AVisibleEntity::ms_oClass))
            fn_7F027BC0(((TUnkModelComponent *)it->GetModelComponent())->m_pModel->m_pUnk54);
    }

    TUnk80135560 *pManager = lbl_80135560;
    T2DList<TUnk80135560::SquadMember> *pSquad;
    for (TINT i = 0; i < 0x18; i++) {
        pSquad = pManager->Unk7F0D6DAC(i);
        if (pManager->Unk7F0D6E54(i) > 0) {
            ABaseEntity *pEnemy = pManager->Unk7F0D4CE0(i, TVector4::VEC_ZERO, TVector4::VEC_POSX, 0, 1, 0, -1, 0, -1);
            fn_7F027BC0(((TUnkModelComponent *)pEnemy->GetModelComponent())->m_pModel->m_pUnk54);
            pManager->Unk7F0D508C(pEnemy);
        }
    }
    T2DList<TUnk80135560::SquadMember>::Iterator it = pSquad->Begin();
    T2DList<TUnk80135560::SquadMember>::Iterator itEnd = pSquad->End();
}

TUnk7F013D50::TUnk7F013D50()
    : m_iSelected(1), m_iSound(-1), m_bPlaying(TFALSE), m_iVoice(-1), m_iOldMask(0xB)
{
    m_fHeldTime = 0.0f;
    m_fStepTime = 0.0f;
    Unk7F013EA4();
}

TUnk7F013D50::~TUnk7F013D50()
{
    fn_7F015B04(m_iVoice, 0.0f);
    for (TINT i = 0; i < NUM_ROWS; i++)
        m_aRows[i].m_oText.RemoveSelf();
}

void TUnk7F013D50::Unk7F013EA4()
{
    TUnk801350BC::ms_pSingleton->Unk7F01211C(1.0f);
    TUnk80135098 *pInput = lbl_80135098;
    m_iOldMask = pInput->m_iUnk134;
    pInput->Unk7F00A374(0);

    TFLOAT fHeight = 0.0f;
    for (TINT i = 0; i < NUM_ROWS; i++) {
        m_aRows[i].m_oText.SetFont(lbl_80135214, 0.0f);
        m_aRows[i].m_oText.m_fScale = 0.8f;
        m_aRows[i].m_oText.m_bDimensionsDirty = TTRUE;
        TStringManager::String16Copy(m_aRows[i].m_wszBuffer, TS16_LITERAL("\000N\000/\000A\000"), -1);
        m_aRows[i].m_oText.SetText(m_aRows[i].m_wszBuffer);
        m_aRows[i].m_oText.SetAnchors(2, 2);
        m_aRows[i].m_oText.SetAlign(2);
        m_aRows[i].m_oText.GetTransform().SetTranslation(-13.0f, i * 10.0f + 10.0f);
        m_aRows[i].m_oText.SetWidth(640.0f);
        fHeight += lbl_80135214->GetTextHeightWrapped(m_aRows[i].m_wszBuffer, 640.0f, 0.8f);
        AddChildTail(&m_aRows[i].m_oText);
    }

    TUnk7F18BD34 *pThis = this;
    pThis->SetDimensions(640.0f, fHeight);
    SetAnchors(1, 1);
    m_oButtons.Unk7F00976C(2, 0, -1.0f);
    m_oButtons.Unk7F00976C(3, 0, -1.0f);
    m_oButtons.Unk7F00976C(4, 0, -1.0f);
    m_oButtons.Unk7F00976C(5, 0, -1.0f);
    m_oButtons.Unk7F00976C(1, 0, -1.0f);
}

void TUnk7F013D50::Tick(TFLOAT a_fDeltaTime)
{
    UpdateColours();
    HandleInput(a_fDeltaTime);
    lbl_801350CC += a_fDeltaTime;
    if (lbl_801350CC >= 0.5f) {
        lbl_801350CC -= 0.5f;
        TStringManager::String16Format(m_aRows[ROW_MEMORY].m_wszBuffer, 120, TS16_LITERAL("\000M\000e\000m\000o\000r\000y\000 \000L\000e\000f\000t\000 \000(\000K\000B\000)\000:\000 \000%\000.\0003\000f\000"), fn_7F013B50() * 0.001f);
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
            strSound = ASoundManager::ms_pSingleton->m_oData.Unk7F014E34(m_iSound);
        TStringManager::String16Format(m_aRows[ROW_SOUND].m_wszBuffer, 120, TS16_LITERAL("\000S\000o\000u\000n\000d\000I\000d\000:\000 \000%\000d\000 \000(\000%\000s\000)\000"), m_iSound, strSound.GetString());
        m_aRows[ROW_SOUND].m_oText.SetText(m_aRows[ROW_SOUND].m_wszBuffer);

        TString16 strTest(m_iVoice == -1 ? "PUSH TO PLAY" : "PUSH TO STOP");
        TStringManager::String16Format(m_aRows[ROW_TEST].m_wszBuffer, 120, TS16_LITERAL("\000T\000e\000s\000t\000 \000S\000t\000a\000t\000u\000s\000:\000 \000%\000s\000"), strTest.GetString());
        m_aRows[ROW_TEST].m_oText.SetText(m_aRows[ROW_TEST].m_wszBuffer);
    }
    TUnk7F18BD34::Tick(a_fDeltaTime);
}

void TUnk7F013D50::UpdateColours()
{
    for (TINT i = 1; i <= ROW_TEST; i++) {
        if (i != m_iSelected)
            m_aRows[i].m_oText.SetColour(0xFFFFFFFF);
        else
            m_aRows[i].m_oText.SetColour(0x00FF00FF);
    }
}

void TUnk7F013D50::HandleInput(TFLOAT a_fDeltaTime)
{
    m_oButtons.Unk7F008E50(a_fDeltaTime);
    if (m_oButtons.Unk7F0097D0(2))
        m_iSelected--;
    if (m_oButtons.Unk7F0097D0(3))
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
        if (m_oButtons.Unk7F0097D0(1) && m_iSound != -1) {
            if (!m_bPlaying) {
                TUnk7F014BB4 &rData = ASoundManager::ms_pSingleton->m_oData;
                m_bPlaying = TTRUE;
                if (m_iVoice == -1) {
                    const TCHAR *szName = rData.m_pSounds->m_pSounds[m_iSound].m_szName;
                    if (rData.Unk7F014DF0(m_iSound) == TTRUE) {
                        m_iVoice = fn_7F0158D4(szName, lbl_80135134->Unk7F029DBC()->GetMatrix().GetTranslation(), -1, -1.0f);
                    } else {
                        switch (rData.Unk7F014E1C(m_iSound)) {
                        case 2:
                            TUnk801350BC::ms_pSingleton->Unk7F01211C(1.0f);
                            m_iVoice = fn_7F01597C(szName);
                            break;
                        case 4:
                            m_iVoice = fn_7F0159BC(szName);
                            break;
                        case 0:
                        case 3:
                            m_iVoice = fn_7F015934(szName, -1);
                            break;
                        }
                    }
                }
            } else if (m_iVoice != -1) {
                fn_7F015B04(m_iVoice, 0.0f);
                m_iVoice = -1;
                m_bPlaying = TFALSE;
            }
        }
        break;
    default:
        if (m_oButtons.Unk7F0097D0(1)) {
            ASoundBank *pBank = ASoundBank::Find(m_iSelected - 1);
            if (pBank->m_bLoaded == TTRUE)
                pBank->UnloadSounds();
            else
                LoadBank(pBank);
        }
        break;
    }
}

void TUnk7F013D50::LoadBank(ASoundBank *a_pBank)
{
    a_pBank->LoadSounds(TNULL);
    do {
        a_pBank->Unk7F020064();
    } while (a_pBank->m_iUnk00 == 1);
}

void TUnk7F013D50::ChangeValue(TINT &a_riValue, TFLOAT a_fDeltaTime)
{
    TBOOL bStep = IsStepDue(a_fDeltaTime);
    TUnk80135098 *pInput = lbl_80135098;
    if (pInput->Unk7F00A960(5) == 1) {
        if (bStep == TTRUE) {
            if (m_fHeldTime >= 2.5f)
                a_riValue += 25;
            else if (m_fHeldTime >= 1.0f)
                a_riValue += 10;
            else
                a_riValue += 1;
        }
        m_fHeldTime += a_fDeltaTime;
    } else if (pInput->Unk7F00A960(4) == 1) {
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

TBOOL TUnk7F013D50::IsStepDue(TFLOAT a_fDeltaTime)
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
    lbl_80135098->Unk7F00A374(m_iOldMask);
}

TBOOL ASoundDebugState::OnUpdate(TFLOAT a_fDeltaTime)
{
    m_oButtons.Unk7F008E50(a_fDeltaTime);
    if (m_oButtons.Unk7F0097D0(6))
        return TTRUE;
    return AGameState::OnUpdate(a_fDeltaTime);
}

void ASoundDebugState::OnInsertion()
{
    m_oButtons.Unk7F00976C(6, 0, -1.0f);
    lbl_80135224->Unk7F0676B4()->AddChildTail(&m_oList);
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
    lbl_800AD55C.Unk7F004CA0(0);
    AGameState::OnRemoval();
}

void ASoundDebugState::OnActivate()
{
    lbl_80135098->Unk7F00A374(0);
    AGameState::OnActivate();
}

TINT T2GenericRedBlackTree::GetNumElements() const
{
    return m_iNumElements;
}
