// Unit 0x7F0278BC-0x7F028DEC: the sound breakpoints' resource, ATRBResource
// (another copy) and more helpers of AModelInstance.
#pragma implementation "ATRBResource.h"

#include <new>
#include "toshi/TObject.h"
#include "toshi/TMatrix44.h"
#include "toshi/TVector4.h"
#include "toshi/TPlane.h"
#include "toshi/TTransformObject.h"
#include "toshi/TString8.h"
#include "toshi/TTRB.h"
#include "game/ACamera.h"
#include "game/ATRBResource.h"
#include "game/AModelInstance.h"
#include "game/TUnk7F027CFC.h"
#include "game/TModelSub44.h"
#include "toshi/TModelAnimInterface.h"
#include "game/TUnk7F081F48.h"

TINT fn_7F015F04(TINT a_iUnk) __asm__("fn_7F015F04");

class TUnk7F02854C : public ATRBResource {
public:
    TUnk7F02854C(const TCHAR *a_szName, const TCHAR *a_szPath) TSTRIPPED;
    virtual ~TUnk7F02854C() {}
    virtual const TCHAR *GetExtension() __asm__("fn_7F0285D4");
};

void TUnk7F027CFC::Unk7F027C74()
{
    if (m_pUnk0C != TNULL) {
        for (TINT i = 0; i < m_pUnk0C->m_iCount; i++) {
            m_pUnk0C->m_pRecords[i].m_iUnk08 = m_pModel->m_pUnk48->Unk7F028700(m_pUnk0C->m_pRecords[i].m_szUnk0C);
        }
    }
}

TBOOL TUnk7F027CFC::Unk7F0282F4(TINT a_iUnk)
{
    TINT iCount = m_oArray.Unk7F0283A0();
    for (TINT i = 0; i < iCount; i++) {
        TINT iId = m_oArray.m_aEntries[i].m_iUnk08;
        if (iId != -1) {
            TINT iResolved = fn_7F015F04(iId);
            if (iResolved != -1 && iResolved == a_iUnk)
                return TFALSE;
        }
    }
    return TTRUE;
}

const TCHAR *TUnk7F02854C::GetExtension()
{
    return "soundBreakpoints.trb";
}
