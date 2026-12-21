// Seeded unit game/Unk7F021144.cpp (remaining functions are still original bytes).

#include <new>
#include "toshi/Defines.h"
#include "toshi/TString16.h"
#include "toshi/TMemory.h"
#include "toshi/TMatrix44.h"

TMatrix44 lbl_800ADA60(1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
TMatrix44 lbl_800ADAA0(-1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
TMatrix44 lbl_800ADAE0(1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
TMatrix44 lbl_800ADB20(-1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);

struct TUnk7F021144Slot {
    TUINT32 m_uiUnk00;
    TUINT32 m_uiUnk04;
    TUINT32 m_uiUnk08;
    TUINT32 m_uiUnk0C;
    TUINT32 m_uiUnk10;
};

class TUnk7F021144 {
public:
    TUINT32 Unk7F021D80(TINT a_iIndex) const __asm__("fn_7F021D80");

    TUINT8 m_aUnk00[0xD8];
    TUnk7F021144Slot m_aSlots[1];
};

TUINT32 TUnk7F021144::Unk7F021D80(TINT a_iIndex) const { return m_aSlots[a_iIndex].m_uiUnk00; }

class TUnk7F0211C4Entry {
public:
    TUINT8 m_aUnk00[0x7c];
    TString16 m_oString; // 0x7c
};

class TUnk7F0211C4 {
public:
    void Unk7F0212CC();
    void Unk7F021434() __asm__("fn_7F021434");

    TUINT8 m_aUnk00[0x68];
    TINT m_iUnk68;
    TUnk7F0211C4Entry m_aEntries[12]; // 0x6c
};

extern TMemory::MemBlock *g_apPoolBlocks[2] __asm__("lbl_801361A0");
extern const TWCHAR lbl_80045EEC[] __asm__("lbl_80045EEC");
extern const TWCHAR lbl_80045F08[] __asm__("lbl_80045F08");
extern const TWCHAR lbl_80045F34[] __asm__("lbl_80045F34");
extern const TWCHAR lbl_80045F50[] __asm__("lbl_80045F50");
extern const TWCHAR lbl_80045F7C[] __asm__("lbl_80045F7C");
extern const TWCHAR lbl_80045F98[] __asm__("lbl_80045F98");
extern const TWCHAR lbl_80045FC4[] __asm__("lbl_80045FC4");
extern const TWCHAR lbl_80045FE4[] __asm__("lbl_80045FE4");
extern const TWCHAR lbl_8004600C[] __asm__("lbl_8004600C");
extern const TWCHAR lbl_8004602C[] __asm__("lbl_8004602C");
extern const TWCHAR lbl_80046054[] __asm__("lbl_80046054");
extern const TWCHAR lbl_80046078[] __asm__("lbl_80046078");

void TUnk7F0211C4::Unk7F0212CC()
{
    TMemory::MemInfo oInfo;
    TMemory::GetMemInfo(oInfo, g_apPoolBlocks[m_iUnk68]);
    m_aEntries[0].m_oString.Format(lbl_80045EEC, oInfo.m_uiTotalSize);
    m_aEntries[1].m_oString.Format(lbl_80045F08, oInfo.m_uiLogicTotalSize);
    m_aEntries[2].m_oString.Format(lbl_80045F34, oInfo.m_uiTotalFree);
    m_aEntries[3].m_oString.Format(lbl_80045F50, oInfo.m_uiLogicTotalFree);
    m_aEntries[4].m_oString.Format(lbl_80045F7C, oInfo.m_uiTotalUsed);
    m_aEntries[5].m_oString.Format(lbl_80045F98, oInfo.m_uiLogicTotalUsed);
    m_aEntries[6].m_oString.Format(lbl_80045FC4, oInfo.m_iNumHoles);
    m_aEntries[7].m_oString.Format(lbl_80045FE4, oInfo.m_iNumProcesses);
    m_aEntries[8].m_oString.Format(lbl_8004600C, oInfo.m_uiLargestHole);
    m_aEntries[9].m_oString.Format(lbl_8004602C, oInfo.m_uiLargestProcess);
    m_aEntries[10].m_oString.Format(lbl_80046054, oInfo.m_uiSmallestHole);
    m_aEntries[11].m_oString.Format(lbl_80046078, oInfo.m_uiSmallestProcess);
    Unk7F021434();
}
