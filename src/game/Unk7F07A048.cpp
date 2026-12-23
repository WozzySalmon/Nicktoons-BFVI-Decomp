#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TMemory.h"
#include "game/TUnk7F07A048.h"
#include "game/TUnk80135224.h"

extern TUnk80135224 *lbl_80135224;

TUnk7F07A048::TUnk7F07A048()
    : m_iUnk08(0), m_oElement(48, 1.0f)
{
    lbl_80135224->Unk7F0676B4()->AddChildTail(&m_oElement);
    m_oElement.SetUnk50(1);
    m_oElement.SetAnchors(0, 4);
    Unk7F07A128();
}

TUnk7F07A048::~TUnk7F07A048()
{
}

void TUnk7F07A048::Unk7F07A128()
{
    m_oElement.SetAlpha(0.75f);
    m_oElement.SetVisible(TFALSE);
    m_iUnk08 = 0;
}
