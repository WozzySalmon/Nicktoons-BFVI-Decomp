#ifndef GAME_ACREDITSMENUSTATE_H
#define GAME_ACREDITSMENUSTATE_H

#include "game/ABaseMenuState.h"
#include "game/TUnk7F008A70.h"

class TUnkItemBase {
public:
    TUINT8 m_aUnk[8];
    virtual ~TUnkItemBase();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5(float *, float *);
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13(TUINT32);
};

class TUnkItem : public TUnkItemBase {
public:
    TUnkItem() __asm__("fn_7F07209C");

    TUINT8 m_aPad0[0x3c];
    int m_iFlags48;
    TUINT8 m_aPad4C[4];
    int m_iFlags50;
    TUINT8 m_aPad54[0x18];
    float m_f6C;
    TUINT8 m_aPad70[4];
    int m_i74;
    TUINT8 m_aPad78[0xc];
};

class TUnk7F049A48 {
public:
    int m_iIndex;

    void Reset() __asm__("fn_7F049A48");
    int *GetNext() __asm__("fn_7F049A54");
    int AtEnd() __asm__("fn_7F049A78");
};

struct SCreditsStyle {
    int m_iFont;
    float m_fUnk4;
    TUINT32 m_uColor;
    float m_fUnkC;
};

class ACreditsMenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    ACreditsMenuState() __asm__("fn_7F049A8C");
    virtual ~ACreditsMenuState();
    virtual int v6(float) __asm__("fn_7F049F74");
    virtual void v7() __asm__("fn_7F049CE4");
    virtual void v8() __asm__("fn_7F049E94");
    virtual void v11() __asm__("fn_7F049C90");
    int fn_7F04A140(float) __asm__("fn_7F04A140");

    TUnk7F008A70 m_oDisplay;
    TUnkItem m_aItems[30];
    int m_iCurrent;
    TUnk7F049A48 m_oSeq;
    SCreditsStyle m_aStyles[7];
    int m_iUnk25DC;
    float m_fUnk25E0;
    float m_fUnk25E4;
    int m_iMode;
};

#endif
