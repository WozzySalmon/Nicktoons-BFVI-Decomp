#ifndef GAME_APROP_H
#define GAME_APROP_H

#include "game/AVisibleEntity.h"
#include "toshi/TObject.h"

class TUnk7F0CB138;
class TVector4;

class AProp : public AVisibleEntity {
    TDECLARE_CLASS();

public:
    void Unk7F0C2134(TINT a_iArg) __asm__("fn_7F0C2134");
    void Unk7F0CAA80(void *a_pProps) __asm__("fn_7F0CAA80");
    TINT Unk7F0CB0E4(const TCHAR *a_szName) __asm__("fn_7F0CB0E4");
    TBOOL Unk7F0CB134(TINT a_iAnim, TFLOAT a_f1, TFLOAT a_f2, TFLOAT a_f3, TFLOAT a_f4) __asm__("fn_7F0CB134");
    TBOOL Unk7F0CB23C(TINT a_iAnim) __asm__("fn_7F0CB23C");
    TUINT8 m_aUnk120[0x10];  // 0x120
    TUINT8 *m_pUnk130;       // 0x130
    TINT m_iUnk134;          // 0x134
    TUnk7F0CB138 *m_pUnk138; // 0x138
    TINT m_iUnk13c;          // 0x13c

    virtual void *Unk7F0CB45C() { return m_pUnk138; }
    virtual void *Unk7F0CB464() { return m_pUnk130; }
    virtual TINT Unk7F0CB46C() { return 0; }

    virtual void Unk7F0CAA60();
    virtual void Unk7F0CAAF0();
    virtual void Unk7F0CB0C4(TFLOAT a_fDelta);
    virtual void Unk7F0CACCC(TVector4 a_oVec);
};

#endif
