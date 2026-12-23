// Unit 0x7F043D8C-0x7F043F4C: TUnk7F043D8C, a movie with a text over it.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "game/TUnk7F043D8C.h"
#include "game/TUnk7F18EC00.h"
#include "game/TUnk80135224.h"

extern TUnk7F18EC00 *lbl_80135774 __asm__("lbl_80135774");
extern TUnk80135224 *lbl_80135224 __asm__("lbl_80135224");

TUnk7F043D8C::TUnk7F043D8C(TINT a_iText, const TCHAR *a_szName, TINT a_iArg1, TINT a_iArg2, AGameState *a_pNext)
    : AMovieState(a_szName, a_iArg1, a_iArg2, a_pNext)
{
    SetText(a_iText);
}

TUnk7F043D8C::~TUnk7F043D8C()
{
    m_oText.RemoveSelf();
}

void TUnk7F043D8C::Unk7F042DC0(TINT a_iFlags)
{
    lbl_80135224->Unk7F0676B4()->AddChildTail(&m_oText);
    AMovieState::Unk7F042DC0(a_iFlags | 8);
}

void TUnk7F043D8C::SetText(TINT a_iText)
{
    TUnk80135224Data *pData = lbl_80135224->m_pUnk58;
    m_oText.Unk7F06867C(lbl_80135774->Unk7F18ECE0(a_iText));
    m_oText.Unk7F068644(&lbl_80135224->m_pUnk58->m_aUnk3EC);
    m_oText.Unk7F0685EC(&lbl_80135224->m_pUnk58->m_aUnk10C);
    m_oText.Unk7F068848(TTRUE);
    m_oText.Unk7F068A18();
    m_oText.SetUnk50(16);
    m_oText.SetAnchors(7, 7);
    m_oText.m_oTransform.SetTranslation(pData->m_fUnkA08, -pData->m_fUnkA0C);
}
