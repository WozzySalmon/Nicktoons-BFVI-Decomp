// Seeded unit game/Unk7F0A116C.cpp (remaining functions are still original bytes).

#include <new>
#include "toshi/Defines.h"
#include "toshi/TRandom.h"
#include "toshi/TVector4.h"

extern TUINT32 lbl_8013533C __asm__("lbl_8013533C");
extern TUINT32 lbl_80135340 __asm__("lbl_80135340");
extern const TFLOAT lbl_80136CAC __asm__("lbl_80136CAC");

struct TUnk7F0A116CParam {
    TUINT8 m_aUnk00[0xC];
    TFLOAT m_fUnk0C;
    TFLOAT m_fUnk10;
    TFLOAT m_fUnk14;
    TFLOAT m_fUnk18;
};

struct TUnk7F0A116CBlockArray {
    TUINT8 m_aUnk00[0xC];
    TVector4 **m_pData;

    TVector4 *&operator[](TINT a_iIndex) { return m_pData[a_iIndex]; }
};

class TUnk7F0A116C {
public:
    void Unk7F0A1458(TINT a_iStart, TINT a_iEnd, TUnk7F0A116CParam *a_pParam) __asm__("fn_7F0A1458");
    void Unk7F0A1624(TINT a_iStart, TINT a_iEnd, TUnk7F0A116CParam *a_pParam) __asm__("fn_7F0A1624");
    void Unk7F0A1858(TINT a_iStart, TINT a_iEnd, TUnk7F0A116CParam *a_pParam) __asm__("fn_7F0A1858");
    void Unk7F0A1A2C(TINT a_iStart, TINT a_iEnd, TUnk7F0A116CParam *a_pParam) __asm__("fn_7F0A1A2C");
    void Unk7F0A1B8C(TINT a_iStart, TINT a_iEnd, TUnk7F0A116CParam *a_pParam) __asm__("fn_7F0A1B8C");
    void Unk7F0A2338(TINT a_iStart, TINT a_iEnd, TUnk7F0A116CParam *a_pParam) __asm__("fn_7F0A2338");
    void Unk7F0A240C(TINT a_iStart, TINT a_iEnd, TUnk7F0A116CParam *a_pParam) __asm__("fn_7F0A240C");
    void Unk7F0A24D4(TINT a_iStart, TINT a_iEnd, TUnk7F0A116CParam *a_pParam) __asm__("fn_7F0A24D4");

    TVector4 &operator[](TINT a_iIndex)
    {
        TINT iBlock = a_iIndex >> lbl_8013533C;
        TINT iElement = a_iIndex & lbl_80135340;
        return m_oBlocks[iBlock][iElement];
    }

    TUnk7F0A116CBlockArray m_oBlocks;
};

struct TUnk7F0A116COwner {
    TUINT8 m_aUnk00[0x30];
    TUnk7F0A116C m_oVec30;

    TUnk7F0A116C &GetVec30() { return m_oVec30; }
    TVector4 &Vec30(TINT a_iIndex) { return m_oVec30[a_iIndex]; }
};

extern TUnk7F0A116COwner *lbl_801353DC __asm__("lbl_801353DC");

TRandom lbl_800CD074;

void TUnk7F0A116C::Unk7F0A1458(TINT a_iStart, TINT a_iEnd, TUnk7F0A116CParam *a_pParam)
{
    for (TINT i = a_iStart; i < a_iEnd; i++) {
        TVector4 &v = (*this)[i];
        v.x = lbl_800CD074.GetFloatSigned();
        v.y = lbl_800CD074.GetFloatSigned();
        v.z = lbl_800CD074.GetFloatSigned();
        v.Normalise();
        v.Multiply(a_pParam->m_fUnk0C);
        v.w = 1.0f;
    }
}

void TUnk7F0A116C::Unk7F0A1624(TINT a_iStart, TINT a_iEnd, TUnk7F0A116CParam *a_pParam)
{
    for (TINT i = a_iStart; i < a_iEnd; i++) {
        TVector4 &v = (*this)[i];
        v.x = lbl_800CD074.GetFloatSigned();
        v.y = lbl_800CD074.GetFloatSigned();
        v.z = lbl_800CD074.GetFloatSigned();
        v.Normalise();
        v.Multiply(a_pParam->m_fUnk0C * lbl_800CD074.GetFloat());
        v.w = 1.0f;
    }
}

void TUnk7F0A116C::Unk7F0A1858(TINT a_iStart, TINT a_iEnd, TUnk7F0A116CParam *a_pParam)
{
    TVector4 v(a_pParam->m_fUnk0C, 0.0f, 0.0f, 1.0f);
    for (TINT i = a_iStart; i < a_iEnd; i++) {
        TVector4 &d = (*this)[i];
        d = v;
        d.x = a_pParam->m_fUnk0C * lbl_800CD074.GetFloat();
        d.RotateY(lbl_800CD074.GetFloatSigned() * lbl_80136CAC);
        d.w = 1.0f;
    }
}

void TUnk7F0A116C::Unk7F0A1A2C(TINT a_iStart, TINT a_iEnd, TUnk7F0A116CParam *a_pParam)
{
    TVector4 v(a_pParam->m_fUnk0C, 0.0f, 0.0f, 1.0f);
    for (TINT i = a_iStart; i < a_iEnd; i++) {
        TVector4 &d = (*this)[i];
        d = v;
        d.RotateY(lbl_800CD074.GetFloatSigned() * lbl_80136CAC);
        d.w = 1.0f;
    }
}

void TUnk7F0A116C::Unk7F0A2338(TINT a_iStart, TINT a_iEnd, TUnk7F0A116CParam *a_pParam)
{
    TUnk7F0A116COwner *pOwner = lbl_801353DC;
    for (TINT i = a_iStart; i < a_iEnd; i++) {
        TVector4 &v = (*this)[i];
        const TVector4 &s = pOwner->m_oVec30[i];
        v.x = -s.x;
        v.y = -s.y;
        v.z = -s.z;
        v.w = s.w;
        v.Normalise();
        v.Multiply(a_pParam->m_fUnk0C);
        v.w = 1.0f;
    }
}

void TUnk7F0A116C::Unk7F0A240C(TINT a_iStart, TINT a_iEnd, TUnk7F0A116CParam *a_pParam)
{
    TUnk7F0A116COwner *pOwner = lbl_801353DC;
    for (TINT i = a_iStart; i < a_iEnd; i++) {
        TVector4 &v = (*this)[i];
        v = pOwner->m_oVec30[i];
        v.Normalise();
        v.Multiply(a_pParam->m_fUnk0C);
        v.w = 1.0f;
    }
}

void TUnk7F0A116C::Unk7F0A24D4(TINT a_iStart, TINT a_iEnd, TUnk7F0A116CParam *a_pParam)
{
    TFLOAT fParam0C = a_pParam->m_fUnk0C;
    TFLOAT fParam10 = a_pParam->m_fUnk10;
    TFLOAT fLower = a_pParam->m_fUnk14;
    TFLOAT fUpper = a_pParam->m_fUnk18;
    TFLOAT fRange = fUpper - fLower;
    for (TINT i = a_iStart; i < a_iEnd; i++) {
        TFLOAT fRand = lbl_800CD074.GetFloat();
        TVector4 &v = (*this)[i];
        v.x = fParam0C * fRand;
        v.y = 0.0f;
        v.z = 0.0f;
        v.w = 1.0f;
        v.RotateY(lbl_800CD074.GetFloatSigned() * lbl_80136CAC);
        v.y = fParam10;
        v.Normalise();
        v.Multiply(lbl_800CD074.GetFloat() * fRange + fLower);
        v.w = 1.0f;
    }
}
