// Registers class ACreditsMenuState.
// Partly decompiled: some class layouts may still be placeholders of the right size.
#include <new>
#include "toshi/TObject.h"
#include "toshi/TMemory.h"
#include "game/ACreditsMenuState.h"
#include "game/TUnkObjBase.h"
#include "game/PoolBlocks.h"

void fn_7F008A70(void *) __asm__("fn_7F008A70");
void fn_7F008AC0(void *, int) __asm__("_._12TUnk7F008A70");

class TUnkObjHolder {
public:
    TUINT8 m_aUnk[4];
    TUnkObjBase *m_pObj;
};

class TUnkBuf {
public:
    void *m_pData;
    int m_iLen;
    void *m_pAlloc;
};

class AEndOfGameState {
public:
    TUnk7F008A70 *m_pDummy;
    TUINT8 m_aUnk[0x15e4];
    AEndOfGameState() __asm__("__15AEndOfGameState");
    void fn_7F050CE4(int) __asm__("Unk7F050CE4__14ABaseMenuStatei");
};

extern int lbl_8004B300[] __asm__("lbl_8004B300");
extern int lbl_80135098 __asm__("lbl_80135098");
extern int lbl_801351B4 __asm__("lbl_801351B4");
extern int lbl_80135214 __asm__("lbl_80135214");
extern int lbl_8013521C __asm__("lbl_8013521C");
extern int lbl_80135224 __asm__("lbl_80135224");
extern void *lbl_801352C8 __asm__("lbl_801352C8");
extern TUnkObjHolder *lbl_80135760 __asm__("lbl_80135760");
extern int lbl_80135764 __asm__("lbl_80135764");
extern int lbl_80135774 __asm__("lbl_80135774");
extern int lbl_80136A78 __asm__("lbl_80136A78");
extern int lbl_800AD588 __asm__("lbl_800AD588");

void fn_7F044EB0() __asm__("fn_7F044EB0");
void fn_7F044C90(void *) __asm__("OnRemoval__14ABaseMenuState");
void fn_7F044D04(void *) __asm__("OnActivate__14ABaseMenuState");
void fn_7F044DEC(void *) __asm__("Unk7F044DEC__14ABaseMenuState");
void fn_7F044C28(void *) __asm__("OnInsertion__14ABaseMenuState");
void fn_7F045014() __asm__("fn_7F045014");
void fn_7F069764(void *) __asm__("fn_7F069764");
void fn_7F18BD10(void *) __asm__("fn_7F18BD10");
void fn_7F18BE50(void *, void *) __asm__("fn_7F18BE50");
void fn_7F00A374(int, int) __asm__("Unk7F00A374__12TUnk80135098i");
void fn_7F008E50(void *, float) __asm__("fn_7F008E50");
int fn_7F0097D0(void *, int) __asm__("fn_7F0097D0");
void fn_7F00976C(void *, int, int, float) __asm__("fn_7F00976C");
void fn_7F072138(void *, float, float) __asm__("fn_7F072138");
void fn_7F072198(void *, void *, float, int) __asm__("fn_7F072198");
int fn_7F07235C(void *) __asm__("Unk7F07235C__12TUnk7F0720E8");
void *fn_7F0676B4(int) __asm__("Unk7F0676B4__12TUnk7F067140");
void *fn_7F18ECE0(int, int) __asm__("fn_7F18ECE0");
void fn_7F177B28(void *, const char *, int) __asm__("__8TString8PCcP11T2Allocator");
void fn_7F177BE8(void *, int) __asm__("_._8TString8");
void fn_7F08B2A8(void *, void *) __asm__("fn_7F08B2A8");
void fn_7F08A550(void *, int, int, int, int) __asm__("fn_7F08A550");

TClass *ACreditsMenuState::GetClass() const { return &ms_oClass; }
TObject *ACreditsMenuState::CreateTObject() { return (TObject *)new ACreditsMenuState(); }
TObject *ACreditsMenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ACreditsMenuState(); }
void ACreditsMenuState::InitialiseClass() {}
void ACreditsMenuState::DeinitialiseClass() {}
TClass ACreditsMenuState::ms_oClass("ACreditsMenuState", &ABaseMenuState::ms_oClass, ACreditsMenuState::CreateTObject, ACreditsMenuState::CreateTObjectInPlace,
                       ACreditsMenuState::InitialiseClass, ACreditsMenuState::DeinitialiseClass, 0x10000,
                       sizeof(ACreditsMenuState), 4);

void TUnk7F049A48::Reset() { m_iIndex = 0; }

int *TUnk7F049A48::GetNext() { return &lbl_8004B300[m_iIndex++]; }

int TUnk7F049A48::AtEnd() { return m_iIndex == 0x120; }

int ACreditsMenuState::fn_7F04A140(float a_fDelta) {
    fn_7F008E50(&m_oDisplay, a_fDelta);
    return fn_7F0097D0(&m_oDisplay, 0) == 1;
}
