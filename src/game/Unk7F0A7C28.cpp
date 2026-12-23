// Unit 0x7F0A7C28-0x7F0A8194: TUnk7F0A7C60, a save file (its slots, settings and checksum).
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "toshi/TStringManager.h"
#include "toshi/TUtil.h"
#include "toshi/TVector2.h"
#include "toshi/TVector4.h"
#include "game/TUnk7F00A754.h"
#include "game/SaveLoad.h"
#include "game/TUnk7F005200.h"
#include "game/TUnk7F0A42D4.h"
#include "game/TUnk7F0A7C60.h"

class TUnk7F021D00 {
public:
    void Unk7F021CD0(TINT a_iValue) __asm__("fn_7F021CD0");
};

extern TUnk7F005200 *lbl_80135098 __asm__("lbl_80135098");

extern TUnk7F00A754 *lbl_8013509C __asm__("lbl_8013509C");

extern TUnk7F021D00 *lbl_801350EC __asm__("lbl_801350EC");

void fn_7F015B84(TFLOAT a_fValue) __asm__("fn_7F015B84");

void fn_7F015BD8(TFLOAT a_fValue) __asm__("fn_7F015BD8");

void fn_7F015C48(TFLOAT a_fValue) __asm__("fn_7F015C48");

void fn_7F015F7C(TINT a_iValue) __asm__("fn_7F015F7C");

TINT fn_800194E8() __asm__("fn_800194E8");

TBOOL TUnk7F0A7C28Record::Unk7F0A7C28()
{
    if (m_iUnk0 != 0)
        return m_oUnk4.Unk7F0A7B44();
    return TTRUE;
}

TUnk7F0A7C60::TUnk7F0A7C60()
{
    m_uiUnk0 = 0x2474;
    m_uiUnk4 = 0x4000;
    m_pUnk8 = (TUINT8 *)TMemalign(0x20, 0x4000);
    TINT iSize = 0x434;
    TUtil::MemSet(m_pUnk8, 0, m_uiUnk4);
    m_pUnkC = (TUnk7F0A7D38 *)(m_pUnk8 + 0x2040);
    TUtil::MemCopy(m_pUnkC, "NT", 2);
    m_pUnkC->m_iUnk4 = iSize;
    Unk7F0A7D5C();
}

TUnk7F0A7C60::~TUnk7F0A7C60()
{
    TFree(m_pUnk8);
}

void TUnk7F0A7D38::Unk7F0A7D38()
{
    m_oUnk420.Unk7F0A7F4C();
}

void TUnk7F0A7C60::Unk7F0A7D5C()
{
    m_pUnkC->Unk7F0A7D38();
}

void TUnk7F0A7C60::Unk7F0A7D80()
{
    TUtil::MemSet(m_pUnkC, 0, 0xC);
    TUtil::MemCopy(m_pUnkC, "NT", 2);
    m_pUnkC->m_iUnk4 = 0x434;
    m_pUnkC->m_iUnk8 = 0;
}

void TUnk7F0A7C60::Unk7F0A7DE4()
{
    m_pUnkC->m_iUnk8 = Unk7F0A7ED4();
}

TBOOL TUnk7F0A7C60::Unk7F0A7E18()
{
    if (TStringManager::String8CompareNoCase(m_pUnkC->m_szMagic, "NT", 2) != 0)
        return TFALSE;

    if (m_pUnkC->m_iUnk4 != 0x434)
        return TFALSE;

    if (m_pUnkC->m_iUnk8 != Unk7F0A7ED4())
        return TFALSE;

    if (!m_pUnkC->m_oUnk420.Unk7F0A8074())
        return TFALSE;

    for (TINT i = 0; i < 3; i++) {
        if (!m_pUnkC->m_aoUnkC[i].Unk7F0A7C28())
            return TFALSE;
    }

    return TTRUE;
}

// The file's checksum, worked out with the checksum field set to 0.
TINT TUnk7F0A7C60::Unk7F0A7ED4()
{
    TINT iOld = m_pUnkC->m_iUnk8;
    m_pUnkC->m_iUnk8 = 0;
    TINT iSum = TUtil::CRC32(m_pUnk8, m_uiUnk0);
    m_pUnkC->m_iUnk8 = iOld;
    return iSum;
}

void TUnk7F0A7C60::Unk7F0A7F20(TUnk7F0A7C60 *a_pSrc)
{
    TUtil::MemCopy(m_pUnk8, a_pSrc->m_pUnk8, m_uiUnk0);
}

void TUnk7F0A7F4C::Unk7F0A7F4C()
{
    m_fUnk0 = 1.0f;
    m_fUnk4 = 1.0f;
    m_fUnk8 = 0.7f;
    if (fn_800194E8() == 0)
        m_uiUnkC = 0;
    else
        m_uiUnkC = 1;
    m_uiUnkD = 0;
    m_uiUnkF = 2;
    m_uiUnkE = 0;
    m_uiUnk10 = 0;
}

void TUnk7F0A7F4C::Unk7F0A7FC4()
{
    fn_7F015BD8(m_fUnk0);
    fn_7F015C48(m_fUnk4);
    fn_7F015B84(m_fUnk8);
    if (fn_800194E8() == 0)
        m_uiUnkC = 0;
    else
        m_uiUnkC = 1;
    fn_7F015F7C(Unk7F0A816C());
    TBOOL bHasManager = lbl_8013509C != TNULL;
    if (bHasManager) {
        lbl_8013509C->Unk7F00D180(m_uiUnkD == 1);
    }
    lbl_80135098->Unk7F00A3B4(m_uiUnkE);
    lbl_801350EC->Unk7F021CD0(m_uiUnk10);
}

TBOOL TUnk7F0A7F4C::Unk7F0A8074()
{
    if (m_fUnk0 < 0.0f || !(m_fUnk0 <= 1.0f))
        return TFALSE;
    if (m_fUnk4 < 0.0f || m_fUnk4 > 1.0f)
        return TFALSE;
    if (m_fUnk8 < 0.0f || m_fUnk8 > 1.0f)
        return TFALSE;
    if (m_uiUnkC > 1 || m_uiUnkD > 1 || m_uiUnkE > 1)
        return TFALSE;
    if (m_uiUnkF > 2)
        return TFALSE;
    return m_uiUnk10 <= 0x1F;
}

void TUnk7F0A7F4C::Unk7F0A8118(TFLOAT a_fValue)
{
    m_fUnk0 = a_fValue;
}

void TUnk7F0A7F4C::Unk7F0A8120(TFLOAT a_fValue)
{
    m_fUnk4 = a_fValue;
}

void TUnk7F0A7F4C::Unk7F0A8128(TFLOAT a_fValue)
{
    m_fUnk8 = a_fValue;
}

void TUnk7F0A7F4C::Unk7F0A8130(TUINT8 a_uiValue)
{
    m_uiUnkC = a_uiValue;
}

void TUnk7F0A7F4C::Unk7F0A8138(void *a_pValue)
{
    if (a_pValue != TNULL)
        m_uiUnkD = 1;
    else
        m_uiUnkD = 0;
}

void TUnk7F0A7F4C::Unk7F0A8154(TUINT8 a_uiValue)
{
    m_uiUnkE = a_uiValue;
}

void TUnk7F0A7F4C::Unk7F0A815C(TUINT8 a_uiValue)
{
    m_uiUnkF = a_uiValue;
}

void TUnk7F0A7F4C::Unk7F0A8164(TUINT8 a_uiValue)
{
    m_uiUnk10 = a_uiValue;
}

TUINT8 TUnk7F0A7F4C::Unk7F0A816C()
{
    return m_uiUnkC;
}

TINT Unk7F0A8174(TINT a_iIndex)
{
    return 1 << a_iIndex;
}

TINT Unk7F0A8180(TINT a_iIndex1, TINT a_iIndex2)
{
    return (1 << a_iIndex1) | (1 << a_iIndex2);
}
