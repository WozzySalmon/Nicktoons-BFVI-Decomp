#ifndef GAME_TUNK7F086C1C_H
#define GAME_TUNK7F086C1C_H

#include "toshi/T2Vector.h"

class ABaseEntity;
class TString8;
class TUnk7F0A7A5C;

class TUnk7F086C1C {
public:
    // The numbers of what is found in a level.
    typedef T2Vector<TINT, 11> Finds;

    ~TUnk7F086C1C();

    void Unk7F087DE8(TFLOAT a_fDeltaTime);
    TBOOL Unk7F089064(const TString8 &a_rcLevel, TINT a_iUnk) __asm__("fn_7F089064");
    // Whether a level is done.
    TBOOL IsLevelDone(const TString8 &a_rcLevel) { return Unk7F089064(a_rcLevel, 4); }
    void Unk7F08B2A8(const TString8 &a_rString) __asm__("fn_7F08B2A8");
    void Unk7F0883C0(const TCHAR *a_szName, ABaseEntity *a_pEntity) __asm__("fn_7F0883C0");
    void Unk7F08B1D4(const TString8 &a_rString) __asm__("fn_7F08B1D4");
    TINT Unk7F0894AC(const TString8 &a_rString, TINT a_iValue) __asm__("fn_7F0894AC");
    void Unk7F089C1C(TINT a_iValue) __asm__("Unk7F089C1C__12TUnk7F086C1Ci");
    TINT Unk7F08B5B0(TINT a_iValue) __asm__("fn_7F08B5B0");
    TINT Unk7F08B6C0(TINT a_iValue) __asm__("Unk7F08B6C0__12TUnk7F086C1Ci");
    TBOOL Unk7F088808() __asm__("fn_7F088808");
    void Unk7F089424() __asm__("fn_7F089424");
    void Unk7F0897B8() __asm__("fn_7F0897B8");
    TBOOL fn_7F08A194(const TCHAR *a_pName) __asm__("fn_7F08A194");
    void Unk7F088B4C() __asm__("fn_7F088B4C");
    TBOOL Unk7F08B0C0(const TString8 &a_rString) __asm__("fn_7F08B0C0");
    // The number of a level by its name.
    TINT GetLevelIndex(const TString8 &a_rcLevel) { return Unk7F08B0C0(a_rcLevel); }
    // The name of the current level.
    const TCHAR *Unk7F088DDC();
    TINT Unk7F08BE50() __asm__("fn_7F08BE50");
    TINT Unk7F08BEAC() __asm__("fn_7F08BEAC");
    void Unk7F08A230();
    TBOOL Unk7F089F78() __asm__("fn_7F089F78");
    void Unk7F08A32C() __asm__("fn_7F08A32C");
    void Unk7F08A550(TINT a_iArg1, TUnk7F0A7A5C *a_pGame, TINT a_iArg3, TINT a_iArg4) __asm__("fn_7F08A550");
    void Unk7F08AAC8() __asm__("fn_7F08AAC8");
    void Unk7F08826C() __asm__("fn_7F08826C");
    void Unk7F088770(TString8 &a_rString, TINT a_iValue) __asm__("Unk7F088770__12TUnk7F086C1CR8TString8i");
    const TCHAR *Unk7F088DF8(TINT a_iIndex) __asm__("fn_7F088DF8");
    TBOOL Unk7F089108(const TString8 &a_rString) __asm__("fn_7F089108");
    TBOOL Unk7F08AE44(const TCHAR *a_szName) __asm__("fn_7F08AE44");
    void Unk7F08AA40() __asm__("fn_7F08AA40");
    // The level that something belongs to, or -1, and which of its four it is.
    TINT Unk7F08B878(const TCHAR *a_szName, TINT *a_piKind) __asm__("fn_7F08B878");
    // The picture of that one, and whether it is found.
    const TCHAR *Unk7F08B984(TINT a_iLevel, TINT a_iKind, TBOOL *a_pbFound) __asm__("fn_7F08B984");
    TBOOL Unk7F089E9C() __asm__("fn_7F089E9C");
    TBOOL Unk7F08A040() __asm__("fn_7F08A040");
    void Unk7F08A7E8(TINT a_iValue) __asm__("fn_7F08A7E8");
    // The number of the current level, or -1.
    TINT Unk7F08A250() __asm__("fn_7F08A250");
    void Unk7F08A2F8();
    void Unk7F088530() __asm__("fn_7F088530");
    TBOOL Unk7F089D78() __asm__("fn_7F089D78");
    TINT Unk7F089FD4() __asm__("Unk7F089FD4__12TUnk7F089F70");
    TBOOL Unk7F089FDC() __asm__("fn_7F089FDC");
    void Unk7F08A48C() __asm__("fn_7F08A48C");
    void Unk7F08C0BC(TINT a_iUnk) __asm__("fn_7F08C0BC");
    TBOOL Unk7F089D3C() __asm__("fn_7F089D3C");
    void Unk7F0885F0() __asm__("fn_7F0885F0");
    void Unk7F08890C() __asm__("fn_7F08890C");
    void Unk7F08BAA8() __asm__("fn_7F08BAA8");
    void Unk7F08BAE8() __asm__("Unk7F08BAE8__12TUnk7F086C1C");
    void Unk7F08BB20() __asm__("fn_7F08BB20");
    void Unk7F08BB84(TINT a_iValue) __asm__("fn_7F08BB84");
    void Unk7F08BDB0(TINT a_iValue1, TINT a_iValue2) __asm__("Unk7F08BDB0__12TUnk7F086C1CP15TUnk7F08BDB0Argi");
    void Unk7F08BC3C(const TCHAR *a_szName, TINT a_iValue) __asm__("fn_7F08BC3C");
    void Unk7F08BF9C(TString8 &a_rString) __asm__("fn_7F08BF9C");
    void Unk7F08C1B0() __asm__("fn_7F08C1B0");
    void Unk7F088314() __asm__("fn_7F088314");

    // What is found in a level, and whether that is found.
    void GetFinds(const TString8 &a_rcLevel, Finds &a_rFinds) __asm__("fn_7F08B6F4");
    TBOOL IsFound(TINT a_iFind) __asm__("fn_7F08B7C8");
    // The name of a level.
    const TWCHAR *GetLevelName(TINT a_iLevel) __asm__("fn_7F088E10");
    // How much is done and found in a game.
    TINT GetNumDone(const TUnk7F0A7A5C &a_rcGame) __asm__("fn_7F08B4D8");
    TINT GetNumFound(const TUnk7F0A7A5C &a_rcGame) __asm__("fn_7F08B51C");
    TINT GetNumToDo() const { return *m_piUnk144; }

    TUINT8 m_aUnk00[0x144];
    TINT *m_piUnk144; // 0x144
    TUINT8 m_aUnk148[0x3D8 - 0x148];
    TINT m_iUnk3D8; // 0x3D8: the bonus level
    TUINT8 m_aUnk3DC[0x424 - 0x3DC];
    TINT m_iUnk424; // 0x424
    TUINT8 m_aUnk428[0x42C - 0x428];
    TINT m_iUnk42C; // 0x42C: 1 in a level
    TUINT8 m_aUnk430[0x48C - 0x430];
    TINT m_iUnk48C; // 0x48C: the buttons don't work
    TUINT8 m_aUnk490[0x494 - 0x490];
    TINT m_iUnk494; // 0x494
};

#endif
