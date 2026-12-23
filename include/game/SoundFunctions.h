#ifndef GAME_SOUNDFUNCTIONS_H
#define GAME_SOUNDFUNCTIONS_H

// The functions over the sound manager that the rest of the game calls
// (src/game/Unk7F0158A8.cpp).

#include "toshi/Defines.h"

class TUnk7F014BB4;
class TVector4;

TINT fn_7F0158A8(const TCHAR *a_szName) __asm__("fn_7F0158A8");
TINT fn_7F0158D4(const TCHAR *a_szName, const TVector4 &a_rcPosition, TINT a_iTrack, TFLOAT a_fDistanceSq) __asm__("fn_7F0158D4");
TINT fn_7F015934(const TCHAR *a_szName, TINT a_iTrack) __asm__("fn_7F015934");
TINT fn_7F01597C(const TCHAR *a_szName) __asm__("fn_7F01597C");
TINT fn_7F0159BC(const TCHAR *a_szName) __asm__("fn_7F0159BC");
TINT fn_7F0159FC(TINT a_iSound, const TVector4 &a_rcPosition, TINT a_iTrack, TFLOAT a_fDistanceSq) __asm__("fn_7F0159FC");
TINT fn_7F015A34(TINT a_iSound, TINT a_iTrack) __asm__("fn_7F015A34");
TINT fn_7F015A64(TINT a_iSound, TINT a_i0, TFLOAT a_fVolume, TFLOAT a_fDelay) __asm__("fn_7F015A64");
TINT fn_7F015AA4(TINT a_iSound) __asm__("fn_7F015AA4");
TINT fn_7F015ACC(TINT a_iSound, TINT a_i1, TINT a_i2) __asm__("fn_7F015ACC");
void fn_7F015B04(TINT a_iVoice, TFLOAT a_fTime) __asm__("fn_7F015B04");
void fn_7F015B2C(TINT a_iGroup, TINT a_bPause) __asm__("fn_7F015B2C");
void fn_7F015B5C(TINT a_iUnk) __asm__("fn_7F015B5C");
void fn_7F015B84(TFLOAT a_fVolume) __asm__("fn_7F015B84");
void fn_7F015BD8(TFLOAT a_fVolume) __asm__("fn_7F015BD8");
void fn_7F015C48(TFLOAT a_fVolume) __asm__("fn_7F015C48");
TBOOL fn_7F015CA8(TINT a_iLevel) __asm__("fn_7F015CA8");
TBOOL fn_7F015CD0(TINT a_iLevel) __asm__("fn_7F015CD0");
TBOOL fn_7F015CF8() __asm__("fn_7F015CF8");
void fn_7F015D1C(TINT a_iUnk1, TINT a_iUnk2) __asm__("fn_7F015D1C");
TINT fn_7F015D4C() __asm__("fn_7F015D4C");
TINT fn_7F015D58(TINT a_iVoice) __asm__("fn_7F015D58");
TBOOL fn_7F015D80(TINT a_iVoice) __asm__("fn_7F015D80");
TBOOL fn_7F015DA8(TINT a_iVoice) __asm__("fn_7F015DA8");
void fn_7F015DD0(TINT a_iVoice, TFLOAT a_fVolume, TFLOAT a_fTime) __asm__("fn_7F015DD0");
void fn_7F015DF8(TINT a_iVoice, TINT a_bPause) __asm__("fn_7F015DF8");
void fn_7F015E28(TINT a_iVoice, const TVector4 &a_rcPosition, TFLOAT a_fTime) __asm__("fn_7F015E28");
TFLOAT fn_7F015E58(TINT a_iGroup) __asm__("fn_7F015E58");
TFLOAT fn_7F015E80() __asm__("fn_7F015E80");
TFLOAT fn_7F015EA8() __asm__("fn_7F015EA8");
TFLOAT fn_7F015EDC() __asm__("fn_7F015EDC");
TINT fn_7F015F04(TINT a_iVoice) __asm__("fn_7F015F04");
TINT fn_7F015F2C(TINT a_iVoice) __asm__("fn_7F015F2C");
TINT fn_7F015F54(TINT a_iVoice) __asm__("fn_7F015F54");
void fn_7F015F7C(TINT a_iMode) __asm__("fn_7F015F7C");
TINT fn_7F015FEC() __asm__("fn_7F015FEC");
TINT fn_7F016018() __asm__("fn_7F016018");
TUnk7F014BB4 *fn_7F016020() __asm__("fn_7F016020");
void fn_7F01602C() __asm__("fn_7F01602C");
void fn_7F016050() __asm__("fn_7F016050");
TBOOL fn_7F016074() __asm__("fn_7F016074");
void fn_7F016090() __asm__("fn_7F016090");
TBOOL fn_7F0160B4(TINT a_iSound) __asm__("fn_7F0160B4");
TBOOL fn_7F0160E0(TINT a_iSound) __asm__("fn_7F0160E0");

// Stops the speech (its code is in the sound library).
extern "C" void fn_7F1ADDA8();

#endif
