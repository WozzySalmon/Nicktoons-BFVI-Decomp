// Unit 0x7F0ACCE0-0x7F0ADAC0: GCSaveLoadState
// (include/game/GCSaveLoadState.h), the base of the memory-card jobs.
#include <new>
#include "toshi/TRenderName.h"
#include "game/GCSaveLoadState.h"
#include "game/SaveLoadSKU.h"
#include "game/TUnk7F06B4D4.h"
#include "game/TUnk7F0697A0.h"
#include "game/TUnk80135224.h"
#include "game/TUnk80196104.h"
#include "toshi/T2Locale.h"
#include "toshi/TMemory.h"


TDEFINE_CLASS(GCSaveLoadState, AGameState, 0x10000, 4);

GCSaveLoadState::GCSaveLoadState() : m_iChoice(0), m_pMenu(TNULL)
{
    m_pSKU = SaveLoadSKU::ms_pSingleton;
}

GCSaveLoadState::~GCSaveLoadState()
{
    m_oPrompts.Dismiss();
    if (m_pMenu) {
        m_pMenu->RemoveSelf();
        delete m_pMenu;
    }
}

void GCSaveLoadState::ShowMessage(TINT a_iText, TINT a_iAnswer1)
{
    m_iChoice = 0;
    m_iAnswer1 = a_iAnswer1;
    m_pMenu = new TUnk7F06B4D4();
    TUnk80135224::ms_pSingleton->GetRootElement()->AddChildTail(m_pMenu);
    ShowPrompts(0);
    m_pMenu->SetUnk50(0x40);
    m_pMenu->Unk7F06BA6C(T2Locale::ms_pSingleton->GetString(a_iText), TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk4C);
    m_pMenu->Unk7F06B9DC(T2Locale::ms_pSingleton->GetString(m_iAnswer1), &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk10C);
    m_pMenu->Unk7F06C580(&TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk3EC, TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk580);
    m_pMenu->Unk7F06BD38(0);
    m_pMenu->Unk7F06C698(2);
    m_pMenu->Unk7F06C0E4(1);
}

void GCSaveLoadState::Ask2(const TWCHAR *a_wszText, TINT a_iAnswer1, TINT a_iAnswer2, TINT a_iSelected, TINT a_iTitle, TINT a_iLabel1, TINT a_iLabel2)
{
    m_iChoice = 0;
    m_iAnswer1 = a_iAnswer1;
    m_iAnswer2 = a_iAnswer2;
    m_pMenu = new TUnk7F06B4D4();
    TUnk80135224::ms_pSingleton->GetRootElement()->AddChildTail(m_pMenu);
    ShowPrompts(0);
    m_pMenu->SetUnk50(0x40);
    if (a_iTitle != -1)
        m_pMenu->Unk7F06BA6C(T2Locale::ms_pSingleton->GetString(a_iTitle), TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk4C);
    m_pMenu->Unk7F06BA6C(a_wszText, TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk4C);
    if (a_iLabel1 == -1)
        m_pMenu->Unk7F06B9DC(T2Locale::ms_pSingleton->GetString(m_iAnswer1), &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk10C);
    else
        m_pMenu->Unk7F06B9DC(T2Locale::ms_pSingleton->GetString(a_iLabel1), &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk10C);
    if (a_iLabel2 == -1)
        m_pMenu->Unk7F06B9DC(T2Locale::ms_pSingleton->GetString(m_iAnswer2), &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk10C);
    else
        m_pMenu->Unk7F06B9DC(T2Locale::ms_pSingleton->GetString(a_iLabel2), &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk10C);
    m_pMenu->Unk7F06C580(&TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk3EC, TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk580);
    m_pMenu->Unk7F06BD38(a_iSelected == m_iAnswer1 ? 0 : 1);
    m_pMenu->Unk7F06C698(2);
    m_pMenu->Unk7F06C0E4(1);
}

void GCSaveLoadState::Ask2(TINT a_iText, TINT a_iAnswer1, TINT a_iAnswer2, TINT a_iSelected, TINT a_iTitle, TINT a_iLabel1, TINT a_iLabel2)
{
    Ask2(T2Locale::ms_pSingleton->GetString(a_iText), a_iAnswer1, a_iAnswer2, a_iSelected, a_iTitle, a_iLabel1, a_iLabel2);
}

void GCSaveLoadState::Ask3(const TWCHAR *a_wszText, TINT a_iAnswer1, TINT a_iAnswer2, TINT a_iAnswer3, TINT a_iSelected, TINT a_iTitle, TINT a_iLabel1, TINT a_iLabel2, TINT a_iLabel3)
{
    m_iChoice = 0;
    m_iAnswer1 = a_iAnswer1;
    m_iAnswer2 = a_iAnswer2;
    m_pMenu = new TUnk7F06B4D4();
    TUnk80135224::ms_pSingleton->GetRootElement()->AddChildTail(m_pMenu);
    ShowPrompts(0);
    m_pMenu->SetUnk50(0x40);
    if (a_iTitle != -1)
        m_pMenu->Unk7F06BA6C(T2Locale::ms_pSingleton->GetString(a_iTitle), TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk4C);
    m_pMenu->Unk7F06BA6C(a_wszText, TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk4C);
    if (a_iLabel1 == -1)
        m_pMenu->Unk7F06B9DC(T2Locale::ms_pSingleton->GetString(m_iAnswer1), &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk10C);
    else
        m_pMenu->Unk7F06B9DC(T2Locale::ms_pSingleton->GetString(a_iLabel1), &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk10C);
    if (a_iLabel2 == -1)
        m_pMenu->Unk7F06B9DC(T2Locale::ms_pSingleton->GetString(m_iAnswer2), &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk10C);
    else
        m_pMenu->Unk7F06B9DC(T2Locale::ms_pSingleton->GetString(a_iLabel2), &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk10C);
    if (a_iLabel3 == -1)
        m_pMenu->Unk7F06B9DC(T2Locale::ms_pSingleton->GetString(m_iAnswer3), &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk10C);
    else
        m_pMenu->Unk7F06B9DC(T2Locale::ms_pSingleton->GetString(a_iLabel3), &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk10C);
    m_pMenu->Unk7F06C580(&TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk3EC, TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk580);
    m_pMenu->Unk7F06BD38(a_iSelected == m_iAnswer1 ? 0 : (a_iSelected == m_iAnswer2 ? 1 : 2));
    m_pMenu->Unk7F06C698(2);
    m_pMenu->Unk7F06C0E4(1);
}

void GCSaveLoadState::Ask3(TINT a_iText, TINT a_iAnswer1, TINT a_iAnswer2, TINT a_iAnswer3, TINT a_iSelected, TINT a_iTitle, TINT a_iLabel1, TINT a_iLabel2, TINT a_iLabel3)
{
    Ask3(T2Locale::ms_pSingleton->GetString(a_iText), a_iAnswer1, a_iAnswer2, a_iAnswer3, a_iSelected, a_iTitle, a_iLabel1, a_iLabel2, a_iLabel3);
}

void GCSaveLoadState::Ask4(const TWCHAR *a_wszText, TINT a_iAnswer1, TINT a_iAnswer2, TINT a_iAnswer3, TINT a_iAnswer4, TINT a_iSelected, TINT a_iTitle, TINT a_iLabel1, TINT a_iLabel2, TINT a_iLabel3, TINT a_iLabel4)
{
    m_iChoice = 0;
    m_iAnswer1 = a_iAnswer1;
    m_iAnswer2 = a_iAnswer2;
    m_iAnswer3 = a_iAnswer3;
    m_iAnswer4 = a_iAnswer4;
    // The screen's size, not used.
    TFLOAT fWidth, fHeight;
    TUnk80135224::ms_pSingleton->GetRootElement()->GetDimensions(fWidth, fHeight);
    m_pMenu = new TUnk7F06B4D4();
    TUnk80135224::ms_pSingleton->GetRootElement()->AddChildTail(m_pMenu);
    ShowPrompts(0);
    m_pMenu->SetUnk50(0x40);
    if (a_iTitle != -1)
        m_pMenu->Unk7F06BA6C(T2Locale::ms_pSingleton->GetString(a_iTitle), TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk4C);
    m_pMenu->Unk7F06BA6C(a_wszText, TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk4C);
    if (a_iLabel1 == -1)
        m_pMenu->Unk7F06B9DC(T2Locale::ms_pSingleton->GetString(m_iAnswer1), &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk10C);
    else
        m_pMenu->Unk7F06B9DC(T2Locale::ms_pSingleton->GetString(a_iLabel1), &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk10C);
    if (a_iLabel2 == -1)
        m_pMenu->Unk7F06B9DC(T2Locale::ms_pSingleton->GetString(m_iAnswer2), &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk10C);
    else
        m_pMenu->Unk7F06B9DC(T2Locale::ms_pSingleton->GetString(a_iLabel2), &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk10C);
    if (a_iLabel3 == -1)
        m_pMenu->Unk7F06B9DC(T2Locale::ms_pSingleton->GetString(m_iAnswer3), &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk10C);
    else
        m_pMenu->Unk7F06B9DC(T2Locale::ms_pSingleton->GetString(a_iLabel3), &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk10C);
    if (a_iLabel4 == -1)
        m_pMenu->Unk7F06B9DC(T2Locale::ms_pSingleton->GetString(m_iAnswer4), &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk10C);
    else
        m_pMenu->Unk7F06B9DC(T2Locale::ms_pSingleton->GetString(a_iLabel4), &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk10C);
    m_pMenu->Unk7F06C580(&TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk3EC, TUnk80135224::ms_pSingleton->m_pUnk58->m_aUnk580);
    m_pMenu->Unk7F06BD38(a_iSelected == m_iAnswer1 ? 0 : (a_iSelected == m_iAnswer2 ? 1 : (a_iSelected == m_iAnswer3 ? 2 : 3)));
    m_pMenu->Unk7F06C698(2);
    m_pMenu->Unk7F06C0E4(1);
}

void GCSaveLoadState::Ask4(TINT a_iText, TINT a_iAnswer1, TINT a_iAnswer2, TINT a_iAnswer3, TINT a_iAnswer4, TINT a_iSelected, TINT a_iTitle, TINT a_iLabel1, TINT a_iLabel2, TINT a_iLabel3, TINT a_iLabel4)
{
    Ask4(T2Locale::ms_pSingleton->GetString(a_iText), a_iAnswer1, a_iAnswer2, a_iAnswer3, a_iAnswer4, a_iSelected, a_iTitle, a_iLabel1, a_iLabel2, a_iLabel3, a_iLabel4);
}

GCSaveLoadState *GCSaveLoadState::Run(TFLOAT a_fDeltaTime)
{
    if (m_pMenu && m_pMenu->Unk7F06CBE0() == TTRUE)
        m_iChoice = m_pMenu->GetUnk140() + 1;
    return TNULL;
}

TBOOL GCSaveLoadState::IsResetPressed()
{
    return TSingleton<TUnk80196104>::ms_pSingleton->Unk7F179514(1);
}

void GCSaveLoadState::DeleteMenu()
{
    m_oPrompts.Dismiss();
    if (m_pMenu) {
        m_pMenu->RemoveSelf();
        delete m_pMenu;
        m_pMenu = TNULL;
    }
}

void GCSaveLoadState::ShowPrompts(TINT a_iPrompts)
{
    m_oPrompts.Dismiss();
    m_oPrompts.ShowPrompts(a_iPrompts);
    m_oPrompts.SetAnchors(7, 7);
    m_oPrompts.SetTransform(0.0f, -TUnk7F0697A0::ms_pSingleton->m_pData->m_fUnk08, 0.0f);
    m_oPrompts.SetUnk50(0x40);
    TUnk80135224::ms_pSingleton->GetRootElement()->AddChildTail(&m_oPrompts);
}
