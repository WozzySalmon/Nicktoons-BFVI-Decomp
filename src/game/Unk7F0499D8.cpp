// Stub written by tools/gen_class_stubs.py: only the registration of
// class ACreditsMenuState: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"
#include "toshi/TMemory.h"

class ABaseMenuState : public TObject {
public:
    static TClass ms_oClass;

    ABaseMenuState() __asm__("fn_7F044A50");
    virtual ~ABaseMenuState();
    virtual void v4() __asm__("fn_7F045094");
    virtual void v5() __asm__("fn_7F04516C");
    virtual int v6(float);
    virtual void v7();
    virtual void v8();
    virtual void v9() __asm__("fn_7F045748");
    virtual void v10() __asm__("fn_7F04568C");
    virtual void v11();
    virtual void v12() __asm__("fn_7F044D98");
    virtual void v13() __asm__("Unk7F045B04__10AGameState");
    virtual void v14() __asm__("fn_7F045064");
    virtual void v15() __asm__("Unk7F045B14__10AGameState");
    virtual void v16() __asm__("fn_7F045174");

    TUINT8 m_aUnk00[0x2c];
    TUINT8 m_aUnk2C[0xc];
    int m_iField38;
    TUINT8 m_aUnk3C[0x254];
    TUINT8 m_aUnk290[0x1338];
};

void fn_7F008A70(void *) __asm__("fn_7F008A70");
void fn_7F008AC0(void *, int) __asm__("fn_7F008AC0");

class TUnk7F008A70 {
public:
    TUINT8 m_aUnk[0x20];
};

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

class TUnkObjBase {
public:
    TUINT8 m_aUnk[8];
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void GetSize(float *, float *);
};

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
    AEndOfGameState() __asm__("fn_7F04C9BC");
    void fn_7F050CE4(int) __asm__("Unk7F050CE4__14ABaseMenuStatei");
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

extern int lbl_8004B300[] __asm__("lbl_8004B300");
extern float lbl_8004B780 __asm__("lbl_8004B780");
extern float lbl_8004B784 __asm__("lbl_8004B784");
extern float lbl_8004B788 __asm__("lbl_8004B788");
extern float lbl_8004B78C __asm__("lbl_8004B78C");
extern float lbl_8004B790 __asm__("lbl_8004B790");
extern float lbl_8004B794 __asm__("lbl_8004B794");
extern char lbl_8004B798[] __asm__("lbl_8004B798");
extern int lbl_80135098 __asm__("lbl_80135098");
extern int lbl_801351B4 __asm__("lbl_801351B4");
extern int lbl_80135214 __asm__("lbl_80135214");
extern int lbl_8013521C __asm__("lbl_8013521C");
extern int lbl_80135224 __asm__("lbl_80135224");
extern void *lbl_801352C8 __asm__("lbl_801352C8");
extern TUnkObjHolder *lbl_80135760 __asm__("lbl_80135760");
extern int lbl_80135764 __asm__("lbl_80135764");
extern int lbl_80135774 __asm__("lbl_80135774");
extern TMemory::MemBlock *lbl_801361A0 __asm__("lbl_801361A0");
extern int lbl_80136A78 __asm__("lbl_80136A78");
extern int lbl_800AD588 __asm__("lbl_800AD588");

void fn_7F044EB0() __asm__("fn_7F044EB0");
void fn_7F044C90(void *) __asm__("fn_7F044C90");
void fn_7F044D04(void *) __asm__("fn_7F044D04");
void fn_7F044DEC(void *) __asm__("fn_7F044DEC");
void fn_7F044C28(void *) __asm__("fn_7F044C28");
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
