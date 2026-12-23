// Unit 0x7F02A738-0x7F02E010: AGameCamera.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"
#include "toshi/TVector4.h"
#include "game/AGameCamera.h"

TClass *AGameCamera::GetClass() const { return &ms_oClass; }
TObject *AGameCamera::CreateTObject() { return (TObject *)new AGameCamera(); }
TObject *AGameCamera::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AGameCamera(); }
void AGameCamera::InitialiseClass() {}
void AGameCamera::DeinitialiseClass() {}
TClass AGameCamera::ms_oClass("AGameCamera", &ACamera::ms_oClass, AGameCamera::CreateTObject, AGameCamera::CreateTObjectInPlace,
                       AGameCamera::InitialiseClass, AGameCamera::DeinitialiseClass, 0x10000,
                       sizeof(AGameCamera), 16);

void AGameCamera::Unk7F02D7FC(TFLOAT *a_pfOut, TBOOL a_bFlag)
{
    m_iUnk3FC = 0;
    for (TINT i = 0; i < m_pUnk560->m_iNumElements; i++) {
        if (&m_pUnk560->m_pElements[i] == m_pUnk3E0 && i <= 4)
            m_iUnk3FC = m_aUnk564[i];
    }

    m_vUnk310 = m_vUnk320;
    m_vUnk310.y = m_pUnk3E0->m_afPosition[1];
    m_vUnk310.Substract(m_pUnk3E0->GetPosition());
    m_vUnk310.NormaliseXZ();
    m_vUnk310.Multiply(m_iUnk3FC != 0 ? -m_pUnk3E0->m_fUnk10 : m_pUnk3E0->m_fUnk10);
    m_vUnk310.y += m_pUnk3E0->m_fUnk14;

    if (m_pUnk3F8 != TNULL) {
        TVector4 vLocal = m_vUnk320;
        vLocal.y = m_pUnk3F8->m_afPosition[1];
        vLocal.Substract(m_pUnk3F8->GetPosition());
        vLocal.NormaliseXZ();
        vLocal.Multiply(m_iUnk3FC != 0 ? -m_pUnk3F8->m_fUnk10 : m_pUnk3F8->m_fUnk10);
        vLocal.y += m_pUnk3F8->m_fUnk14;
        TFLOAT fDenom = m_aParams[19].m_fValue;
        TFLOAT fBlend = m_fUnk3F4 / fDenom;
        m_vUnk310.Lerp3(m_vUnk310, vLocal, fBlend);
    }

    if (a_bFlag != TFALSE && m_iUnk3FC == 0) {
        TVector4 vLocal = m_vUnk310;
        vLocal.Normalise();
        vLocal.Multiply(m_pUnk3E0->m_fUnk10 + m_aParams[20].m_fValue);
        m_vUnk310.Lerp3(m_vUnk310, vLocal, m_fUnk378);
    }

    m_vUnk310.Add(m_vUnk320);
    *a_pfOut = m_pUnk3E0->m_fUnk0C;
}
