// Seeded unit game/Unk7F09E480.cpp (remaining functions are still original bytes).

#include <new>
#include "toshi/Defines.h"
#include "toshi/TMath.h"
#include "toshi/TVector4.h"

class TUnk7F09E480 {
public:
    void Unk7F09ECB0() __asm__("fn_7F09ECB0");
};

void TUnk7F09E480::Unk7F09ECB0() {}

extern TUINT32 lbl_8013533C __asm__("lbl_8013533C");
extern TUINT32 lbl_80135340 __asm__("lbl_80135340");
extern const TFLOAT lbl_80054F78[] __asm__("lbl_80054F78");
extern const TFLOAT lbl_80054F7C[] __asm__("lbl_80054F7C");

extern "C" TFLOAT fn_7F1E897C(TFLOAT a_fValue);

struct TUnk7F09F98CParam {
    TUINT8 m_aUnk00[0xC];
    TFLOAT m_fUnk0C;
    TFLOAT m_fUnk10;
};

struct TUnk7F09F98CBlockArray {
    TUINT8 m_aUnk00[0xC];
    TVector4 **m_pData;

    TVector4 *&operator[](TINT a_iIndex) { return m_pData[a_iIndex]; }
};

struct TUnk7F09F98CVectorArray {
    TUnk7F09F98CBlockArray m_oBlocks;

    TVector4 &operator[](TINT a_iIndex)
    {
        TINT iBlock = a_iIndex >> lbl_8013533C;
        TINT iElement = a_iIndex & lbl_80135340;
        return m_oBlocks[iBlock][iElement];
    }
};

class TUnk7F09F98C {
public:
    void Unk7F09F010(TINT a_iStart, TINT a_iEnd, TFLOAT a_fDelta, TUnk7F09F98CParam *a_pParam) __asm__("fn_7F09F010");

    TUINT8 m_aUnk00[0x30];
    TUnk7F09F98CVectorArray m_oVec30;
    TUnk7F09F98CVectorArray m_oVec40;
    TUINT8 m_aUnk50[0xF0];
};

void TUnk7F09F98C::Unk7F09F010(TINT a_iStart, TINT a_iEnd, TFLOAT a_fDelta, TUnk7F09F98CParam *a_pParam)
{
    TFLOAT fScale = lbl_80054F78[0] - a_pParam->m_fUnk0C * a_fDelta;
    if (!(a_pParam->m_fUnk10 <= lbl_80054F7C[0])) {
        TFLOAT fMinSq = a_pParam->m_fUnk10 * a_pParam->m_fUnk10;
        for (TINT i = a_iStart; i < a_iEnd; i++) {
            TVector4 &v = m_oVec40[i];
            TFLOAT fMag = v.MagnitudeSq();
            if (!(fMag <= fMinSq)) {
                fMag = fn_7F1E897C(fMag);
                TFLOAT fFactor = fMag * fScale;
                v.Multiply(TMath::Max(fFactor, a_pParam->m_fUnk10) / fMag);
            }
        }
    } else {
        for (TINT i = a_iStart; i < a_iEnd; i++)
            m_oVec40[i].Multiply(fScale);
    }
}
