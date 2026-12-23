// What is on the cheat screen.
#include <new>
#include "toshi/T2Locale.h"
#include "toshi/TMemory.h"
#include "game/AApplication.h"
#include "game/GUICommon.h"
#include "game/TUnk7F021D00.h"
#include "game/TUnk7F05FBD0.h"
#include "game/TUnk7F0665A4.h"
#include "game/TUnk7F0A7C60.h"
#include "game/TUnk80135098.h"
#include "game/TUnk80135224.h"

TUnk7F05FBD0::TUnk7F05FBD0()
    : m_oBox(TFALSE, TFALSE, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374), m_bAccepted(TFALSE)
{
    Init();
    SetUnk50(4);
}

TUnk7F05FBD0::~TUnk7F05FBD0()
{
    m_oTitle.RemoveSelf();
    m_oKeys.RemoveSelf();
}

void TUnk7F05FBD0::Init()
{
    TUnk80135224Data *pData = TUnk80135224::ms_pSingleton->m_pUnk58;
    m_oTitle.ShowText(T2Locale::ms_pSingleton->GetString(0x71), TTRUE);
    m_oTitle.SetStyle(&TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk34);
    m_oBox.SetDimensions(pData->m_vUnk6D4.x, pData->m_vUnk6D4.y);
    m_oTitle.SetAnchors(0, 0);
    m_oKeys.SetAnchors(0, 0);
    m_oBox.SetAnchors(0, 0);
    m_oCode.SetAnchors(0, 0);
    m_oTitle.m_oTransform.SetTranslation(pData->m_vUnk6B4.x, pData->m_vUnk6B4.y);
    m_oKeys.m_oTransform.SetTranslation(pData->m_vUnk6BC.x, pData->m_vUnk6BC.y);
    m_oBox.m_oTransform.SetTranslation(pData->m_vUnk6C4.x, pData->m_vUnk6C4.y);
    m_oCode.m_oTransform.SetTranslation(pData->m_vUnk6CC.x, pData->m_vUnk6CC.y);
    TFLOAT fWidth, fHeight;
    TUnk80135224::ms_pSingleton->GetRootElement()->GetDimensions(fWidth, fHeight);
    SetDimensions(fWidth, fHeight);
    AddChildTail(&m_oTitle);
    AddChildTail(&m_oBox);
    AddChildTail(&m_oKeys);
    AddChildTail(&m_oCode);
    TUnk80135098::ms_pSingleton->Unk7F00A374(9);
    m_oInput.Unk7F00976C(0x2D, TFALSE, -1.0f);
    m_oInput.Unk7F00976C(0x2E, TFALSE, -1.0f);
    const TVector2 *pPositions = pData->m_avUnk724;
    for (TINT i = 0; i < NUM_PROMPTS; i++) {
        m_aPrompts[i].m_oTransform.SetTranslation(pPositions[i].x, pPositions[i].y);
        m_aPrompts[i].SetAnchors(0, 0);
        TFLOAT fPromptWidth, fPromptHeight;
        m_aPrompts[i].GetDimensions(fPromptWidth, fPromptHeight);
        SetElementScale(&m_aPrompts[i], pData->m_fUnk750);
        m_aPrompts[i].SetDimensions(fPromptWidth * pData->m_fUnk750, fPromptHeight * pData->m_fUnk750);
        AddChildTail(&m_aPrompts[i]);
    }
    m_aPrompts[0].ShowPrompts(5);
    m_aPrompts[1].ShowPrompts(6);
    m_aPrompts[2].ShowPrompts(7);
    m_aPrompts[PROMPT_Accept].ShowPrompts(8);
    m_aPrompts[4].ShowPrompts(9);
}

void TUnk7F05FBD0::Tick(TFLOAT a_fDeltaTime)
{
    m_oInput.Unk7F008E50(a_fDeltaTime);
    if (m_oKeys.m_iPressed != -1)
        m_oCode.AddDigit(m_oKeys.m_iPressed);
    TUnk7F05E8C0 &rCode = m_oCode;
    if (m_oInput.Unk7F0097D0(0x2D) == TTRUE)
        rCode.RemoveDigit();
    if (rCode.m_bFound == TTRUE) {
        m_aPrompts[PROMPT_Accept].SetVisible(TTRUE);
        if (m_oInput.Unk7F0097D0(0x2E) == TTRUE) {
            m_bAccepted = TTRUE;
            TINT iCheat = rCode.m_iCheat;
            lbl_801350EC->Unk7F021D0C(iCheat, TTRUE);
            TUnk7F0A7F4C &rSettings = g_oTheApp.m_pUnk28->m_pUnkC->m_oUnk420;
            rSettings.Unk7F0A8164(rSettings.m_uiUnk10 | (1 << iCheat));
        }
    } else {
        m_aPrompts[PROMPT_Accept].SetVisible(TFALSE);
    }
    TUnk7F18BD34::Tick(a_fDeltaTime);
}
