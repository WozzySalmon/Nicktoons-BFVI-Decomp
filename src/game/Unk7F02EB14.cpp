// Stub written by tools/gen_class_stubs.py: only the registration of
// class AMesh: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"
#include "toshi/T2DList.h"
#include "toshi/TMatrix44.h"
#include "toshi/TEvent.h"
#include "toshi/TMemory.h"
#include "toshi/TTRB.h"
#include "toshi/TSingleton.h"
#include "toshi/TDList.h"
#include "game/TUnk7F031BE0.h"

class TMesh {
public:
    static TClass ms_oClass;
};

class AMesh {
    TDECLARE_CLASS();

    TUINT8 m_aUnk[0x14];
};

TDEFINE_CLASS_NORUNTIME(AMesh, TMesh, 0x10000, 1);

class TUnk7F030D20Data {
public:
    void *m_apUnk00[8];
    TINT m_iUnk20;
};

class TUnk7F02EB14;
template <> class TSingleton<TUnk7F02EB14> {
public:
    TSingleton();
    ~TSingleton();

    static TUnk7F02EB14 *ms_pSingleton __asm__("lbl_80135138");
};

class TUnk7F02EB14 : public TSingleton<TUnk7F02EB14> {
public:
    TUnk7F02EB14();
    virtual ~TUnk7F02EB14();

    TINT m_iUnk04;
    TINT m_iUnk08;
    TUnk7F030D20Data *m_pUnk0C;
    TINT m_iUnk10;
    TFLOAT m_fUnk14;
    TINT m_iUnk18;
    TINT m_iUnk1C;
    TINT m_iUnk20;
    TINT m_iUnk24;
    TINT m_iUnk28;
    TINT m_iUnk2C;
    TINT m_iUnk30;
    TGenericEmitter m_oEmitter;
    TGenericDList m_oList;
    TINT m_iUnk48;
    TINT m_iUnk4C;
    TINT m_iUnk50;
    TINT m_iUnk54;
    TUINT32 m_uiUnk58;
    TINT m_iUnk5C;
    struct TColor16 {
        TUINT32 m_aui[4];
    };
    TColor16 m_oUnk60;
    TINT m_iUnk70;
    TINT m_iUnk74;
    TINT m_iUnk78;

    void *Unk7F030D20();
    void Unk7F02F8B8();
};

extern const TUnk7F02EB14::TColor16 lbl_80047070 __asm__("lbl_80047070");

inline TSingleton<TUnk7F02EB14>::TSingleton()
{
    ms_pSingleton = static_cast<TUnk7F02EB14 *>(this);
}

inline TSingleton<TUnk7F02EB14>::~TSingleton()
{
    ms_pSingleton = TNULL;
}

TUnk7F02EB14::TUnk7F02EB14()
    : m_iUnk04(0), m_iUnk08(0), m_pUnk0C(0), m_iUnk10(0), m_fUnk14(140.0f),
      m_iUnk18(0), m_iUnk1C(0), m_iUnk20(0), m_iUnk24(0), m_iUnk30(0), m_oEmitter(this)
{
    m_iUnk48 = 1;
    m_uiUnk58 = 0xFF000000;
    m_iUnk4C = 0;
    m_iUnk50 = 0;
    m_oUnk60 = lbl_80047070;
    m_iUnk70 = 0;
    m_iUnk74 = 0;
}

TUnk7F031BE0::~TUnk7F031BE0()
{
    TFree(m_pUnk18);
    TFree(m_pUnk1C);
}

void *TUnk7F02EB14::Unk7F030D20()
{
    TUnk7F030D20Data &rData = *m_pUnk0C;
    return rData.m_apUnk00[rData.m_iUnk20];
}

class TMatrixStack {
public:
    void Unk7F055528();
    TMatrix44 &Top();

    TINT m_iTop;
    TUINT8 m_aUnk04[0xC];
    TMatrix44 m_aMatrices[20];
};

void TMatrixStack::Unk7F055528()
{
    m_iTop = 0;
}

TMatrix44 &TMatrixStack::Top()
{
    return m_aMatrices[m_iTop];
}

class TTextureNode : public T2GenericDList::Node {
public:
    TUINT8 m_aUnk08[0xC];
};

template <>
T2DList<TTextureNode>::Iterator T2DList<TTextureNode>::Begin() const
{
    return Iterator(m_oRoot.m_pNext);
}

template <>
T2DList<TTextureNode>::Iterator T2DList<TTextureNode>::End() const
{
    return Iterator(const_cast<T2GenericDList::Node *>(&m_oRoot));
}

template <>
TBOOL T2DList<TTextureNode>::IsEmpty() const
{
    return m_oRoot.m_pNext == &m_oRoot;
}

class TTextureStack {
public:
    TUINT8 m_aUnk00[0xC];
    TINT m_iCount;

    TINT Unk7F05AA38();
};

TINT TTextureStack::Unk7F05AA38()
{
    return m_iCount;
}

class TMaterialTableEntry {
public:
    TUINT8 m_aUnk00[8];
    void *m_pUnk08;
    TINT m_iUnk0C;
    TINT m_iUnk10;
    TINT m_iUnk14;
    TFLOAT m_fUnk18;
    TFLOAT m_fUnk1C;
    TFLOAT m_fUnk20;
    TFLOAT m_fUnk24;
};

class TMaterialLibrary {
public:
    TUINT8 m_aUnk00[0xC];
    TMaterialTableEntry *m_pEntries;

    TMaterialTableEntry &GetEntry(TINT a_iIndex);
    void *Unk7F032660(TINT a_iIndex);
};

TMaterialTableEntry &TMaterialLibrary::GetEntry(TINT a_iIndex)
{
    return m_pEntries[a_iIndex];
}

class TUnk7F033410 : public TTRB {
public:
    TUnk7F033410();
    void Unk7F033454() __asm__("fn_7F033454");

    TINT m_iUnk140;
    TUINT8 m_aUnk144[0xC];
    TFLOAT m_fUnk150;
    TFLOAT m_fUnk154;
    TFLOAT m_fUnk158;
    TFLOAT m_fUnk15C;
    TINT m_iUnk160;

    void Unk7F03359C(TINT a_iValue);
};

extern TUnk7F033410 *lbl_80135150 __asm__("lbl_80135150");

TUnk7F033410::TUnk7F033410()
{
    m_iUnk140 = 0;
    lbl_80135150 = this;
    Unk7F033454();
}

void TUnk7F033410::Unk7F03359C(TINT a_iValue)
{
    m_iUnk160 = a_iValue;
}

void TUnk7F02EB14::Unk7F02F8B8()
{
    TINT iData;
    m_oEmitter.Throw(&iData);
}

class ATextureLibraryManager {
public:
    void *Unk7F031540(void *a_pArg) __asm__("fn_7F031540");
    void *Unk7F0313AC(void *a_pArg);
};

void *ATextureLibraryManager::Unk7F0313AC(void *a_pArg)
{
    return Unk7F031540(a_pArg);
}

void *TMaterialLibrary::Unk7F032660(TINT a_iIndex)
{
    return m_pEntries[a_iIndex].m_pUnk08;
}

class TUnk7F032A38 {
public:
    union {
        TINT m_iUnk00;
        TFLOAT m_fUnk00;
    };
    TFLOAT m_fUnk04;
    TINT m_iUnk08;
    TINT m_iUnk0C;
    TINT m_iUnk10;

    void Unk7F032A08();
    void Unk7F032A78(TMaterialTableEntry &a_rEntry, TFLOAT &a_rU, TFLOAT &a_rV, TUINT a_uiTick, TFLOAT a_fDelta);
    TFLOAT Unk7F032C14(TFLOAT &a_rValue, TFLOAT a_fDelta) __asm__("fn_7F032C14");
    TFLOAT Unk7F032C84(TFLOAT &a_rValue, TFLOAT a_fSpeed, TFLOAT a_fAmplitude, TFLOAT a_fDelta) __asm__("fn_7F032C84");
    TFLOAT Unk7F032CEC(TFLOAT &a_rValue, TFLOAT a_fSpeed, TFLOAT a_fAmplitude, TFLOAT a_fDelta) __asm__("fn_7F032CEC");
    TFLOAT Unk7F032DD0(TFLOAT &a_rValue, TFLOAT a_fSpeed, TFLOAT a_fAmplitude, TFLOAT a_fDelta) __asm__("fn_7F032DD0");
    void Unk7F032A38(TMaterialTableEntry &a_rEntry, TFLOAT &a_rU, TFLOAT &a_rV, TUINT a_uiTick, TFLOAT a_fDelta);
    void Unk7F032E54(TMaterialTableEntry &a_rEntry, TFLOAT &a_rU, TFLOAT &a_rV, TUINT a_uiTick, TFLOAT a_fDelta) __asm__("fn_7F032E54");
};

void TUnk7F032A38::Unk7F032A38(TMaterialTableEntry &a_rEntry, TFLOAT &a_rU, TFLOAT &a_rV, TUINT a_uiTick, TFLOAT a_fDelta)
{
    switch (m_iUnk0C) {
    case 0:
        Unk7F032A78(a_rEntry, a_rU, a_rV, a_uiTick, a_fDelta);
        break;
    case 1:
        Unk7F032E54(a_rEntry, a_rU, a_rV, a_uiTick, a_fDelta);
        break;
    }
}

void TUnk7F032A38::Unk7F032A08()
{
    m_iUnk0C = 3;
    m_iUnk10 = 0;
}

class TRenderDisplayMode {
public:
    TINT m_iWidth;
    TINT m_iHeight;
    TUINT8 m_aUnk08[4];
};

class TRenderInterface : public TObject {
public:
    virtual TBOOL CreateDisplay(const void *a_pParams) = 0;
    virtual TBOOL DestroyDisplay() = 0;
    virtual TBOOL Update(TFLOAT a_fDeltaTime) = 0;
    virtual TBOOL BeginScene() = 0;
    virtual TBOOL EndScene() = 0;
    virtual void *GetCurrentDevice() = 0;
    virtual TRenderDisplayMode *GetCurrentDisplayParams() = 0;
    virtual TBOOL Create();
    virtual TBOOL Destroy();

    void FlushDyingResources() __asm__("fn_7F17EEDC");

    static TRenderInterface *GetSingleton() { return ms_pSingleton; }

    static TRenderInterface *ms_pSingleton __asm__("lbl_80136944");
};

TUnk7F02EB14::~TUnk7F02EB14()
{
    TRenderInterface::GetSingleton()->FlushDyingResources();
    TRenderInterface::GetSingleton()->FlushDyingResources();
    TRenderInterface::GetSingleton()->FlushDyingResources();
    TRenderInterface::GetSingleton()->Destroy();
    if (TRenderInterface::GetSingleton() != TNULL) {
        delete TRenderInterface::GetSingleton();
    }
}

class TUnk7F031C38 {
public:
    TUINT8 m_aUnk00[0x24];
    TINT m_iUnk24;
    TINT m_iUnk28;
    TINT m_iUnk2C;
    TINT m_iUnk30;

    void Unk7F0324D4(TFLOAT &a_rX, TFLOAT &a_rY, TFLOAT &a_rWidth, TFLOAT &a_rHeight);
};

void TUnk7F031C38::Unk7F0324D4(TFLOAT &a_rX, TFLOAT &a_rY, TFLOAT &a_rWidth, TFLOAT &a_rHeight)
{
    TRenderDisplayMode *pMode = TRenderInterface::GetSingleton()->GetCurrentDisplayParams();
    a_rWidth = (TFLOAT)pMode->m_iWidth - (TFLOAT)m_iUnk28 - (TFLOAT)m_iUnk24;
    a_rHeight = (TFLOAT)pMode->m_iHeight - (TFLOAT)m_iUnk30 - (TFLOAT)m_iUnk2C;
    a_rX = (TFLOAT)m_iUnk24;
    a_rY = (TFLOAT)m_iUnk2C;
}


void TUnk7F032A38::Unk7F032A78(TMaterialTableEntry &a_rEntry, TFLOAT &a_rU, TFLOAT &a_rV, TUINT a_uiTick, TFLOAT a_fDelta)
{
    if (m_iUnk10 == a_uiTick) {
        a_rU = m_fUnk00;
        a_rV = m_fUnk04;
        return;
    }

    m_iUnk10 = a_uiTick;

    switch (a_rEntry.m_iUnk10) {
    case 1:
        a_rU = Unk7F032C14(m_fUnk00, a_rEntry.m_fUnk18 * a_fDelta);
        break;
    case 2:
        a_rU = Unk7F032C84(m_fUnk00, a_rEntry.m_fUnk18, a_rEntry.m_fUnk1C, a_fDelta);
        break;
    case 3:
        a_rU = Unk7F032CEC(m_fUnk00, a_rEntry.m_fUnk18, a_rEntry.m_fUnk1C, a_fDelta);
        break;
    case 4:
        a_rU = Unk7F032DD0(m_fUnk00, a_rEntry.m_fUnk18, a_rEntry.m_fUnk1C, a_fDelta);
        break;
    }

    switch (a_rEntry.m_iUnk14) {
    case 1:
        a_rV = Unk7F032C14(m_fUnk04, a_rEntry.m_fUnk20 * a_fDelta);
        break;
    case 2:
        a_rV = Unk7F032C84(m_fUnk04, a_rEntry.m_fUnk20, a_rEntry.m_fUnk24, a_fDelta);
        break;
    case 3:
        a_rV = Unk7F032CEC(m_fUnk04, a_rEntry.m_fUnk20, a_rEntry.m_fUnk24, a_fDelta);
        break;
    case 4:
        a_rV = Unk7F032DD0(m_fUnk04, a_rEntry.m_fUnk20, a_rEntry.m_fUnk24, a_fDelta);
        break;
    }
}

