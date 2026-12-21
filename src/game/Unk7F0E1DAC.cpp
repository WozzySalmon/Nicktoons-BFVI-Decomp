// Seeded unit game/Unk7F0E1DAC.cpp (remaining functions are still original bytes).

#include <new>
#include "toshi/Defines.h"

struct TUnk7F0E1DACL3 {
    TUINT8 m_aPad00[0x24];
    TFLOAT m_fUnk24;
    TFLOAT m_fUnk28;
    TFLOAT m_fUnk2C;
    TFLOAT m_fUnk30;
    TFLOAT m_fUnk34;
    TUINT8 m_aPad38[0x40 - 0x38];
    TUINT32 m_uiUnk40;
    TUINT32 m_uiUnk44;
    TUINT8 m_aPad48[0x4C - 0x48];
    TUINT32 m_uiUnk4C;
    TFLOAT m_fUnk50;
    TFLOAT m_fUnk54;
    TFLOAT m_fUnk58;
    TFLOAT m_fUnk5C;
    TFLOAT m_fUnk60;
    TFLOAT m_fUnk64;
    TUINT32 m_uiUnk68;
    TUINT32 m_uiUnk6C;
    TUINT32 m_uiUnk70;
    TUINT8 m_aPad74[0x84 - 0x74];
    TFLOAT m_fUnk84;
    TFLOAT m_fUnk88;
    TFLOAT m_fUnk8C;
    TFLOAT m_fUnk90;
    TFLOAT m_fUnk94;
    TFLOAT m_fUnk98;
};
struct TUnk7F0E1DACL2 { TUINT8 m_aPad[0x14]; TUnk7F0E1DACL3 *m_pUnk14; };
struct TUnk7F0E1DACL1 { TUINT8 m_aPad[0x78]; TUnk7F0E1DACL2 *m_pUnk78; };

struct TScheduleTask {
    TINT m_iTask;
    TFLOAT m_fTime;
};

struct TScheduleEntry {
    const TScheduleTask *m_pTasks;
    TINT m_iNumTasks;
    TINT m_iUnk8;
    const TCHAR *m_pName;

    void Set(TINT a_iId, const TScheduleTask *a_pTasks, TINT a_iNumTasks, TINT a_iUnk8, const TCHAR *a_pName) __asm__("fn_7F161D44");
};

struct TScheduleTable {
    TINT m_iBase;
    TScheduleEntry m_aEntries[1];

};

extern const TScheduleTask lbl_8005CF64[] __asm__("lbl_8005CF64");
extern const TCHAR lbl_8005CF7C[] __asm__("lbl_8005CF7C");

extern TScheduleTable lbl_800CD864;

struct TUnkRootData {
    TUnk7F0E1DACL1 *m_pUnk00;
    TUINT32 m_uUnk04;
    TUINT32 m_uUnk08;
};

class TUnk7F0CF19C : public TUnkRootData {
public:
    TUINT8 m_aUnk0C[0x18 - 0x0C];
    TUINT8 m_aUnk18[0x20 - 0x18];
    TINT m_iUnk20;
    TINT m_iUnk24;
    TUINT8 m_aUnk28[0xD0 - 0x28];
    void *m_pUnkD0;
    TUINT8 m_aUnkD4[0xEC - 0xD4];
};

class TUnk7F0E1DAC : public TUnk7F0CF19C {
public:
    TBOOL Unk7F15F8C4(TFLOAT *a_pOut0, TFLOAT *a_pOut1) __asm__("fn_7F15F8C4");
    TBOOL Unk7F15F8DC(TFLOAT *a_pOut0, TFLOAT *a_pOut1) __asm__("fn_7F15F8DC");
    TFLOAT Unk7F15F8F4() __asm__("fn_7F15F8F4");

    TUINT32 Unk7F0E1EA0() const __asm__("fn_7F0E1EA0");
    TUINT32 Unk7F0E1EB4() const;
    TUINT32 Unk7F0E1EC8() const;
    TUINT32 Unk7F0E1EDC() const;
    TUINT32 Unk7F0E1EF0() const;
    TBOOL Unk7F0E1F04(TFLOAT *a_pOut0, TFLOAT *a_pOut1, TINT a_iIndex) __asm__("fn_7F0E1F04");
    TBOOL Unk7F0E1F70(TFLOAT *a_pOut0, TFLOAT *a_pOut1, TINT a_iIndex) __asm__("fn_7F0E1F70");
    TFLOAT Unk7F0E1FDC() __asm__("fn_7F0E1FDC");
    TFLOAT Unk7F0E201C() const;
    TFLOAT Unk7F0E2030() const;
    TFLOAT Unk7F0E2044() const;
    TUINT32 Unk7F0E2058() const;
    void Unk7F0E206C(TFLOAT *a_p0, TFLOAT *a_p1, TFLOAT *a_p2,
                     TFLOAT *a_p3, TFLOAT *a_p4, TFLOAT *a_p5) __asm__("fn_7F0E206C");
    TFLOAT Unk7F0E22F4() const;
    TFLOAT Unk7F0E2308() const;
};

class TUnk7F0DDC88Base : public TUnkRootData {
public:
    TFLOAT Unk7F0D41C4() const __asm__("fn_7F0D41C4");
    TScheduleEntry *Unk7F0D429C(TINT a_iId) __asm__("fn_7F0D429C");

    TUINT8 m_aUnk0C[0x40 - 0x0C];
    TUnk7F0CF19C *m_pUnk40;
    TINT m_iUnk44;
    TINT m_iUnk48;
};

class TUnk7F0E20F8 : public TUnk7F0DDC88Base {
public:
    void Unk7F0E2164() __asm__("fn_7F0E2164");
    TFLOAT Unk7F0E22B0() __asm__("fn_7F0E22B0");
    TScheduleEntry *Unk7F0E231C(TINT a_iId) __asm__("fn_7F0E231C");
};

TUINT32 TUnk7F0E1DAC::Unk7F0E1EA0() const { return m_pUnk00->m_pUnk78->m_pUnk14->m_uiUnk68; }
TUINT32 TUnk7F0E1DAC::Unk7F0E1EB4() const { return m_pUnk00->m_pUnk78->m_pUnk14->m_uiUnk6C; }
TUINT32 TUnk7F0E1DAC::Unk7F0E1EC8() const { return m_pUnk00->m_pUnk78->m_pUnk14->m_uiUnk70; }
TUINT32 TUnk7F0E1DAC::Unk7F0E1EDC() const { return m_pUnk00->m_pUnk78->m_pUnk14->m_uiUnk40; }
TUINT32 TUnk7F0E1DAC::Unk7F0E1EF0() const { return m_pUnk00->m_pUnk78->m_pUnk14->m_uiUnk44; }

TBOOL TUnk7F0E1DAC::Unk7F0E1F04(TFLOAT *a_pOut0, TFLOAT *a_pOut1, TINT a_iIndex)
{
    if (a_iIndex == -1)
        a_iIndex = m_iUnk24;
    if (a_iIndex == 0) {
        *a_pOut0 = m_pUnk00->m_pUnk78->m_pUnk14->m_fUnk84;
        *a_pOut1 = m_pUnk00->m_pUnk78->m_pUnk14->m_fUnk88;
        return TTRUE;
    }
    return Unk7F15F8C4(a_pOut0, a_pOut1);
}

TBOOL TUnk7F0E1DAC::Unk7F0E1F70(TFLOAT *a_pOut0, TFLOAT *a_pOut1, TINT a_iIndex)
{
    if (a_iIndex == -1)
        a_iIndex = m_iUnk24;
    if (a_iIndex == 0) {
        *a_pOut0 = m_pUnk00->m_pUnk78->m_pUnk14->m_fUnk8C;
        *a_pOut1 = m_pUnk00->m_pUnk78->m_pUnk14->m_fUnk90;
        return TTRUE;
    }
    return Unk7F15F8DC(a_pOut0, a_pOut1);
}

TFLOAT TUnk7F0E1DAC::Unk7F0E1FDC()
{
    if (m_iUnk24 == 0)
        return m_pUnk00->m_pUnk78->m_pUnk14->m_fUnk94;
    return Unk7F15F8F4();
}

TFLOAT TUnk7F0E1DAC::Unk7F0E201C() const { return m_pUnk00->m_pUnk78->m_pUnk14->m_fUnk24; }
TFLOAT TUnk7F0E1DAC::Unk7F0E2030() const { return m_pUnk00->m_pUnk78->m_pUnk14->m_fUnk28; }
TFLOAT TUnk7F0E1DAC::Unk7F0E2044() const { return m_pUnk00->m_pUnk78->m_pUnk14->m_fUnk2C; }
TUINT32 TUnk7F0E1DAC::Unk7F0E2058() const { return m_pUnk00->m_pUnk78->m_pUnk14->m_uiUnk4C; }

void TUnk7F0E1DAC::Unk7F0E206C(TFLOAT *a_p0, TFLOAT *a_p1, TFLOAT *a_p2,
                                TFLOAT *a_p3, TFLOAT *a_p4, TFLOAT *a_p5)
{
    *a_p0 = m_pUnk00->m_pUnk78->m_pUnk14->m_fUnk50;
    *a_p1 = m_pUnk00->m_pUnk78->m_pUnk14->m_fUnk60;
    *a_p2 = m_pUnk00->m_pUnk78->m_pUnk14->m_fUnk54;
    *a_p3 = m_pUnk00->m_pUnk78->m_pUnk14->m_fUnk64;
    *a_p4 = m_pUnk00->m_pUnk78->m_pUnk14->m_fUnk58;
    *a_p5 = m_pUnk00->m_pUnk78->m_pUnk14->m_fUnk5C;
}

void TUnk7F0E20F8::Unk7F0E2164()
{
    lbl_800CD864.m_iBase = 0x35;
    lbl_800CD864.m_aEntries[0].Set(0x35, lbl_8005CF64, 3, 2, lbl_8005CF7C);
}

TFLOAT TUnk7F0E20F8::Unk7F0E22B0()
{
    if (m_pUnk40->m_iUnk24 == 0)
        return Unk7F0D41C4();
    return m_pUnk00->m_pUnk78->m_pUnk14->m_fUnk98;
}

TFLOAT TUnk7F0E1DAC::Unk7F0E22F4() const { return m_pUnk00->m_pUnk78->m_pUnk14->m_fUnk30; }
TFLOAT TUnk7F0E1DAC::Unk7F0E2308() const { return m_pUnk00->m_pUnk78->m_pUnk14->m_fUnk34; }

TScheduleEntry *TUnk7F0E20F8::Unk7F0E231C(TINT a_iId)
{
    TBOOL bInRange = TFALSE;
    if (a_iId >= lbl_800CD864.m_iBase)
        bInRange = a_iId < lbl_800CD864.m_iBase + 1;
    if (bInRange)
        return &lbl_800CD864.m_aEntries[a_iId - lbl_800CD864.m_iBase];
    return Unk7F0D429C(a_iId);
}
