// Unit 0x7F0158A8-0x7F01610C: functions over the sound manager
// (include/game/ASoundManager.h), which the rest of the game calls.

#include <new>
#include "game/ASoundManager.h"
#include "game/TUnk7F0A7C60.h"

class TUnk801350C0 {
public:
    void Unk7F0135E0(TFLOAT a_fVolume) __asm__("fn_7F0135E0");
};

extern TUnk801350C0 *lbl_801350C0;

// The game's save data, with the options at 0x420.
struct TUnk7F0158A8Save {
    TUINT8 m_aUnk000[0x420];
    TUnk7F0A7F4C m_oOptions; // 0x420
};

struct TUnk7F0158A8App {
    TUINT8 m_aUnk00[0xC];
    TUnk7F0158A8Save *m_pSave; // 0xC
};

extern TUnk7F0158A8App *lbl_800AD584[];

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

TINT fn_7F0158A8(const TCHAR *a_szName)
{
    return ASoundManager::GetSingleton()->m_oData.Unk7F0156F0(a_szName);
}

TINT fn_7F0158D4(const TCHAR *a_szName, const TVector4 &a_rcPosition, TINT a_iTrack, TFLOAT a_fDistanceSq)
{
    ASoundManager *pManager = ASoundManager::GetSingleton();
    return pManager->Unk7F017134(pManager->m_oData.Unk7F0156F0(a_szName), a_rcPosition, a_fDistanceSq, a_iTrack);
}

TINT fn_7F015934(const TCHAR *a_szName, TINT a_iTrack)
{
    ASoundManager *pManager = ASoundManager::GetSingleton();
    return pManager->Unk7F016E40(pManager->m_oData.Unk7F0156F0(a_szName), a_iTrack);
}

TINT fn_7F01597C(const TCHAR *a_szName)
{
    ASoundManager *pManager = ASoundManager::GetSingleton();
    return pManager->Unk7F01AFA0(pManager->m_oData.Unk7F0156F0(a_szName));
}

TINT fn_7F0159BC(const TCHAR *a_szName)
{
    ASoundManager *pManager = ASoundManager::GetSingleton();
    return pManager->Unk7F01B024(pManager->m_oData.Unk7F0156F0(a_szName));
}

TINT fn_7F0159FC(TINT a_iSound, const TVector4 &a_rcPosition, TINT a_iTrack, TFLOAT a_fDistanceSq)
{
    return ASoundManager::GetSingleton()->Unk7F017134(a_iSound, a_rcPosition, a_fDistanceSq, a_iTrack);
}

TINT fn_7F015A34(TINT a_iSound, TINT a_iTrack)
{
    return ASoundManager::GetSingleton()->Unk7F016E40(a_iSound, a_iTrack);
}

TINT fn_7F015A64(TINT a_iSound, TINT a_i0, TFLOAT a_fVolume, TFLOAT a_fDelay)
{
    return ASoundManager::GetSingleton()->Unk7F016F1C(a_iSound, a_fVolume, a_i0, a_fDelay, -1, -2, -1, -1);
}

TINT fn_7F015AA4(TINT a_iSound)
{
    return ASoundManager::GetSingleton()->Unk7F01AFA0(a_iSound);
}

TINT fn_7F015ACC(TINT a_iSound, TINT a_i1, TINT a_i2)
{
    return ASoundManager::GetSingleton()->Unk7F01B0A8(a_iSound, a_i1, a_i2);
}

void fn_7F015B04(TINT a_iVoice, TFLOAT a_fTime)
{
    ASoundManager::GetSingleton()->Unk7F01726C(a_iVoice, a_fTime);
}

void fn_7F015B2C(TINT a_iGroup, TINT a_bPause)
{
    ASoundManager::GetSingleton()->Unk7F017EB4(a_iGroup, a_bPause);
}

void fn_7F015B5C(TINT a_iUnk)
{
    ASoundManager::GetSingleton()->Unk7F01AF7C(a_iUnk);
}

// The volumes of the options menu: the music's...
void fn_7F015B84(TFLOAT a_fVolume)
{
    lbl_800AD584[0]->m_pSave->m_oOptions.Unk7F0A8128(a_fVolume);
    ASoundManager::GetSingleton()->Unk7F0177F0(2, a_fVolume, 0.0f);
}

// ...the effects'...
void fn_7F015BD8(TFLOAT a_fVolume)
{
    lbl_800AD584[0]->m_pSave->m_oOptions.Unk7F0A8118(a_fVolume);
    ASoundManager::GetSingleton()->Unk7F0177F0(3, a_fVolume, 0.0f);
    ASoundManager::GetSingleton()->Unk7F0177F0(0, a_fVolume, 0.0f);
}

// ...and the speech's.
void fn_7F015C48(TFLOAT a_fVolume)
{
    lbl_800AD584[0]->m_pSave->m_oOptions.Unk7F0A8120(a_fVolume);
    ASoundManager::GetSingleton()->Unk7F0177F0(4, a_fVolume, 0.0f);
    lbl_801350C0->Unk7F0135E0(a_fVolume);
}

// The linker left a function out here; only its 0.0f is left. What it did is a
// guess.
void TSTRIPPED fn_7F0158A8_Stripped(TINT a_iVoice)
{
    ASoundManager::GetSingleton()->Unk7F01726C(a_iVoice, 0.0f);
}

TBOOL fn_7F015CA8(TINT a_iLevel)
{
    return ASoundManager::GetSingleton()->Unk7F01B38C(a_iLevel);
}

TBOOL fn_7F015CD0(TINT a_iLevel)
{
    return ASoundManager::GetSingleton()->Unk7F01B3E8(a_iLevel);
}

TBOOL fn_7F015CF8()
{
    return ASoundManager::GetSingleton()->Unk7F01B3C4();
}

void fn_7F015D1C(TINT a_iUnk1, TINT a_iUnk2)
{
    ASoundManager::GetSingleton()->Unk7F01B4A4(a_iUnk1, a_iUnk2);
}

TINT fn_7F015D4C()
{
    return ASoundManager::GetSingleton()->m_oReverb.m_iUnk10;
}

TINT fn_7F015D58(TINT a_iVoice)
{
    return ASoundManager::GetSingleton()->Unk7F018168(a_iVoice);
}

TBOOL fn_7F015D80(TINT a_iVoice)
{
    return ASoundManager::GetSingleton()->Unk7F018124(a_iVoice);
}

TBOOL fn_7F015DA8(TINT a_iVoice)
{
    return ASoundManager::GetSingleton()->Unk7F01A298(a_iVoice);
}

void fn_7F015DD0(TINT a_iVoice, TFLOAT a_fVolume, TFLOAT a_fTime)
{
    ASoundManager::GetSingleton()->Unk7F01751C(a_iVoice, a_fVolume, a_fTime);
}

void fn_7F015DF8(TINT a_iVoice, TINT a_bPause)
{
    ASoundManager::GetSingleton()->Unk7F017B3C(a_iVoice, a_bPause);
}

void fn_7F015E28(TINT a_iVoice, const TVector4 &a_rcPosition, TFLOAT a_fTime)
{
    ASoundManager::GetSingleton()->Unk7F01798C(a_iVoice, a_rcPosition, a_fTime);
}

TFLOAT fn_7F015E58(TINT a_iGroup)
{
    return ASoundManager::GetSingleton()->Unk7F0178C8(a_iGroup);
}

TFLOAT fn_7F015E80()
{
    return ASoundManager::GetSingleton()->Unk7F0178C8(2);
}

TFLOAT fn_7F015EA8()
{
    ASoundManager::GetSingleton()->Unk7F0178C8(3);
    return ASoundManager::GetSingleton()->Unk7F0178C8(0);
}

TFLOAT fn_7F015EDC()
{
    return ASoundManager::GetSingleton()->Unk7F0178C8(4);
}

TINT fn_7F015F04(TINT a_iVoice)
{
    return ASoundManager::GetSingleton()->Unk7F016DFC(a_iVoice);
}

TINT fn_7F015F2C(TINT a_iVoice)
{
    return ASoundManager::GetSingleton()->Unk7F01B12C(a_iVoice);
}

TINT fn_7F015F54(TINT a_iVoice)
{
    return ASoundManager::GetSingleton()->Unk7F01B220(a_iVoice);
}

// Mono (0) or stereo (1).
void fn_7F015F7C(TINT a_iMode)
{
    ASoundManager *pManager = ASoundManager::GetSingleton();
    switch (a_iMode) {
    case 0:
        pManager->Unk7F019E24(2);
        break;
    case 1:
        pManager->Unk7F019E24(4);
        break;
    }
    lbl_800AD584[0]->m_pSave->m_oOptions.Unk7F0A8130(a_iMode);
}

TINT fn_7F015FEC()
{
    TINT iMode = ASoundManager::GetSingleton()->m_iSpeakerMode;
    if (iMode == 2)
        return 0;
    if (iMode == 4)
        return 1;
    return 2;
}

TINT fn_7F016018()
{
    return 0x11;
}

TUnk7F014BB4 *fn_7F016020()
{
    return &ASoundManager::GetSingleton()->m_oData;
}

void fn_7F01602C()
{
    ASoundManager::GetSingleton()->Unk7F016730();
}

void fn_7F016050()
{
    ASoundManager::GetSingleton()->Unk7F0173E4();
}

TBOOL fn_7F016074()
{
    return (TUINT)(ASoundManager::GetSingleton()->m_iLoadState - 1) <= 1;
}

void fn_7F016090()
{
    ASoundManager::GetSingleton()->Unk7F01B4C8();
}

TBOOL fn_7F0160B4(TINT a_iSound)
{
    return ASoundManager::GetSingleton()->m_oData.Unk7F014DC4(a_iSound);
}

TBOOL fn_7F0160E0(TINT a_iSound)
{
    return ASoundManager::GetSingleton()->m_oData.Unk7F015668(a_iSound);
}
