// Unit 0x7F0A75D8-0x7F0A7938: TUnk7F0A7828, a particle that is a square facing the camera.
#include <new>
#include "toshi/TTextureNames.h"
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

// A particle that is a square facing the camera for three seconds.
class TUnk7F0A7828 : public TUnk7F0A42D4 {
public:
    TUnk7F0A7828();
    virtual ~TUnk7F0A7828();
    virtual void Unk7F0A7894();
    virtual void Unk7F0A78A4();
    virtual TINT Unk7F0A48C8(TINT a_iValue);
    virtual TBOOL Unk7F0A78C4(TFLOAT a_fValue);
    virtual void Unk7F0A78EC();

    static void Unk7F0A75D8(TUnk7F0A5AF0Item *a_pItem, TINT a_iVertex, TINT a_iIndex, TUnk7F0A42D4 *a_pThis);
    static void Unk7F0A7774(TUnk7F0A5AF0Item *a_pItem, TINT a_iVertex, TINT a_iIndex, TUnk7F0A42D4 *a_pThis);
    static void Unk7F0A77E4(TUnk7F0A5AF0Item *a_pItem, TINT a_iVertex, TINT a_iIndex, TUnk7F0A42D4 *a_pThis);

    TUINT8 m_aUnk28[0x8];
    TFLOAT m_fUnk30; // 0x30: its age
};

class TUnk7F0A4968 {
public:
    TUINT8 m_aUnk00[0xF0];
    TVector4 m_avUnkF0[4];
};

extern TUnk7F0A4968 *lbl_80135470 __asm__("lbl_80135470");

class TUnk7F0A5AF0Item {
public:
    void SetPosition(TINT a_iVertex, const TVector4 &a_rOffset, const TVector4 &a_rCentre)
    {
        m_pUnk3C[a_iVertex].Add(a_rOffset.AsVector3(), a_rCentre.AsVector3());
    }

    void SetColour(TINT a_iVertex, TINT a_iColour) { m_pUnk40[a_iVertex] = a_iColour; }

    void SetTexCoord(TINT a_iVertex, TFLOAT a_fU, TFLOAT a_fV)
    {
        m_pUnk44[a_iVertex].Set(a_fU, a_fV);
    }

    TUINT8 m_aUnk00[0x3C];
    TVector3 *m_pUnk3C;  // 0x3C: positions
    TINT *m_pUnk40;      // 0x40: colours
    TVector2 *m_pUnk44;  // 0x44: texture coordinates
};

void TUnk7F0A7828::Unk7F0A75D8(TUnk7F0A5AF0Item *a_pItem, TINT a_iVertex, TINT a_iIndex, TUnk7F0A42D4 *a_pThis)
{
    TVector4 v0;
    TVector4 v1;
    TVector4 v2;
    TVector4 v3;

    TFLOAT fSize = 3.0f;
    v0.Multiply(lbl_80135470->m_avUnkF0[0], fSize);
    v2.Multiply(lbl_80135470->m_avUnkF0[2], fSize);
    v1.Multiply(lbl_80135470->m_avUnkF0[1], fSize);
    v3.Multiply(lbl_80135470->m_avUnkF0[3], fSize);

    a_pItem->SetPosition(a_iVertex, v0, a_pThis->m_vUnk00);
    a_pItem->SetPosition(a_iVertex + 1, v2, a_pThis->m_vUnk00);
    a_pItem->SetPosition(a_iVertex + 2, v1, a_pThis->m_vUnk00);
    a_pItem->SetPosition(a_iVertex + 3, v3, a_pThis->m_vUnk00);
}

void TUnk7F0A7828::Unk7F0A7774(TUnk7F0A5AF0Item *a_pItem, TINT a_iVertex, TINT a_iIndex, TUnk7F0A42D4 *a_pThis)
{
    a_pItem->SetTexCoord(a_iVertex, 0.0f, 1.0f);
    a_pItem->SetTexCoord(a_iVertex + 1, 0.0f, 1.0f);
    a_pItem->SetTexCoord(a_iVertex + 2, 0.0f, 1.0f);
    a_pItem->SetTexCoord(a_iVertex + 3, 0.0f, 1.0f);
}

void TUnk7F0A7828::Unk7F0A77E4(TUnk7F0A5AF0Item *a_pItem, TINT a_iVertex, TINT a_iIndex, TUnk7F0A42D4 *a_pThis)
{
    a_pItem->SetColour(a_iVertex, -1);
    a_pItem->SetColour(a_iVertex + 1, -1);
    a_pItem->SetColour(a_iVertex + 2, -1);
    a_pItem->SetColour(a_iVertex + 3, -1);
}

TUnk7F0A7828::TUnk7F0A7828() {}

TUnk7F0A7828::~TUnk7F0A7828() {}

void TUnk7F0A7828::Unk7F0A7894()
{
    m_fUnk30 = 0.0f;
}

void TUnk7F0A7828::Unk7F0A78A4()
{
    TUnk7F0A42D4::Unk7F0A78A4();
}

TBOOL TUnk7F0A7828::Unk7F0A78C4(TFLOAT a_fValue)
{
    m_fUnk30 += a_fValue;
    return m_fUnk30 <= 3.0f;
}

void TUnk7F0A7828::Unk7F0A78EC()
{
    Unk7F0A4470(Unk7F0A75D8, Unk7F0A7774, Unk7F0A77E4, Unk7F0A465C, this);
}

TINT TUnk7F0A7828::Unk7F0A48C8(TINT a_iValue)
{
    return a_iValue * 4;
}
