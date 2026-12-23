#include <new>
#include "toshi/TObject.h"
#include "toshi/TBitField.h"
#include "toshi/TMatrix44.h"
#include "toshi/TVector4.h"
#include "game/AFairy.h"

extern TVector4 lbl_800CFFF0 __asm__("_8TVector4.VEC_ZERO");
extern TVector4 lbl_800CFE40 __asm__("lbl_800CFE40");
extern void *lbl_8013558C;

void *fn_7F10E378(void *a_pArg, TINT a_iArg) __asm__("fn_7F10E378");
void fn_7F161F18(void *a_pArg, const TMatrix44 &a_rcMat) __asm__("SetTransform__21AEntityModelComponentRC9TMatrix44");

TDEFINE_CLASS_NORUNTIME(AFairy, AVisibleEntity, 0x10000, 1);

AFairy::AFairy(TFLOAT a_f)
    : m_fUnk124(a_f)
{
    m_vUnk130 = lbl_800CFFF0;
    m_vUnk140 = lbl_800CFFF0;
    m_vUnk150 = lbl_800CFE40;
    m_pUnk70->m_Values[0] |= 0x100;
}

AFairy::~AFairy() {}

void AFairy::Unk7F0CBEE0()
{
    AVisibleEntity::Unk7F0CBEE0();
    m_pUnk120 = (TUnkAFairyModel *)fn_7F10E378(lbl_8013558C, 5);
    TVector4 v = m_pUnk120->m_vUnk40;
    v.y -= Unk7F0FCDA8()->m_fUnk88;
    v.x += Unk7F0FCDA8()->m_fUnk90;
    Unk7F0C2838(v);
    fn_7F161F18(Unk7F0CC3F0(), m_oTransform);
    AVisibleEntity::SetState(0);
}

TUnkAFairyData *AFairy::Unk7F0FCDA8()
{
    return m_pUnk120->m_pUnk78->m_pUnk14;
}

