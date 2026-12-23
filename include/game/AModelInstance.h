#ifndef GAME_AMODELINSTANCE_H
#define GAME_AMODELINSTANCE_H

#include "toshi/TVector4.h"

class TMatrix44;
class TModelAnimInterface;
class TModelSub44;
class TUnk7F027CFC;
class TUnk7F081F48;
class TUnk7F17BC10;

class AModelInstance {
public:
    // m_uiUnk5C
    enum {
        FLAG_Visible = 1
    };

    virtual ~AModelInstance();

    void Unk7F026FA8(TBOOL a_bFlag);
    void Unk7F027010(TBOOL a_bFlag);
    void Unk7F02688C(TMatrix44 &a_rOut) __asm__("fn_7F02688C");
    void Unk7F0267A0(TFLOAT a_fDeltaTime) __asm__("fn_7F0267A0");
    void Update(TFLOAT a_fDeltaTime)
    {
        if (m_pUnk4C != TNULL)
            Unk7F0267A0(a_fDeltaTime);
    }
    void Unk7F0268FC(const TVector4 &a_rcPosition) __asm__("fn_7F0268FC");
    void Unk7F026F7C() __asm__("fn_7F026F7C");
    void Unk7F026FD0(const TVector4 &a_rcDirection) __asm__("fn_7F026FD0");
    void Unk7F027008(TUINT32 a_uiColour) __asm__("fn_7F027008");
    void Unk7F027038(TUINT32 a_uiColour) __asm__("fn_7F027038");
    void Unk7F027668(TUnk7F17BC10 *a_pUnk) __asm__("fn_7F027668");
    void SetMatrix(const TMatrix44 &a_rcMatrix) __asm__("fn_7F02685C");
    TINT GetNode(const TCHAR *a_szBone) __asm__("fn_7F0269B4");
    void GetBoneMatrix(TINT a_iNode, TMatrix44 *a_pMatrix) __asm__("fn_7F026A38");
    void Unk7F026618(TUnk7F17BC10 *a_pUnk);
    void SetVisible(TBOOL a_bVisible) TSTRIPPED;
    void SetScale(TFLOAT a_fScale) TSTRIPPED;
    TBOOL IsFlagged(TUINT a_uiFlag) const TSTRIPPED;

    TUINT8 m_aUnk00[0x20];
    TVector4 m_vScale;              // 0x20 (w 1.0f)
    TUINT8 m_aUnk30[0x14];          // 0x30
    TModelSub44 *m_pUnk44;          // 0x44
    TModelAnimInterface *m_pUnk48;  // 0x48
    TUnk7F17BC10 *m_pUnk4C;         // 0x4C
    TUnk7F081F48 *m_pUnk50;         // 0x50
    TUnk7F027CFC *m_pUnk54;         // 0x54
    TUINT8 m_aUnk58[4];             // 0x58
    TUINT16 m_uiUnk5C;              // 0x5C
};

inline void AModelInstance::SetVisible(TBOOL a_bVisible)
{
    if (a_bVisible)
        m_uiUnk5C |= FLAG_Visible;
    else
        m_uiUnk5C &= ~FLAG_Visible;
}

inline void AModelInstance::SetScale(TFLOAT a_fScale) { m_vScale.Set(a_fScale, a_fScale, a_fScale, 1.0f); }
inline TBOOL AModelInstance::IsFlagged(TUINT a_uiFlag) const { return (m_uiUnk5C & a_uiFlag) != 0; }

#endif
