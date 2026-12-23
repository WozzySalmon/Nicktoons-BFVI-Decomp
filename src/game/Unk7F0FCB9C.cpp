#include <new>
#include "toshi/TQuaternion.h"
#include "toshi/TObject.h"
#include "toshi/TBitField.h"
#include "toshi/TMatrix44.h"
#include "toshi/TVector4.h"
#include "game/AFairy.h"

extern TVector4 lbl_800CFFF0 __asm__("_8TVector4.VEC_ZERO");
extern void *lbl_8013558C;

void *fn_7F10E378(void *a_pArg, TINT a_iArg) __asm__("Unk7F10E378__12TUnk8013558Ci");

TDEFINE_CLASS_NORUNTIME(AFairy, AVisibleEntity, 0x10000, 1);

AFairy::AFairy(TFLOAT a_f)
    : m_fUnk124(a_f)
{
    m_vUnk130 = lbl_800CFFF0;
    m_vUnk140 = lbl_800CFFF0;
    m_vUnk150 = *(const TVector4 *)&TQuaternion::IDENTITY;
    m_pFlags->m_uFlags |= 0x100;
}

AFairy::~AFairy() {}

void AFairy::Create()
{
    AVisibleEntity::Create();
    m_pUnk120 = (TUnkAFairyModel *)fn_7F10E378(lbl_8013558C, 5);
    TVector4 v = m_pUnk120->m_vUnk40;
    v.y -= Unk7F0FCDA8()->m_fUnk88;
    v.x += Unk7F0FCDA8()->m_fUnk90;
    SetPosition(v);
    GetModelComponent()->SetTransform(m_oMatrix);
    AVisibleEntity::SetState(0);
}

TUnkAFairyData *AFairy::Unk7F0FCDA8()
{
    return m_pUnk120->m_pUnk78->m_pUnk14;
}

