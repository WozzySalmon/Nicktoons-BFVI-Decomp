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

class TUnk7F02EB14 {
public:
    TUINT8 m_aUnk00[0xC];
    TUnk7F030D20Data *m_pUnk0C;
    TUINT8 m_aUnk10[0x24];
    TGenericEmitter m_oEmitter;

    void *Unk7F030D20();
    void Unk7F02F8B8();
};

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
    TUINT8 m_aUnk0C[0x1C];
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

class TUnk7F033410 {
public:
    TUINT8 m_aUnk00[0x160];
    TINT m_iUnk160;

    void Unk7F03359C(TINT a_iValue);
};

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
    TINT m_iUnk00;
    TFLOAT m_fUnk04;
    TINT m_iUnk08;
    TINT m_iUnk0C;
    TINT m_iUnk10;

    void Unk7F032A08();
};

void TUnk7F032A38::Unk7F032A08()
{
    m_iUnk0C = 3;
    m_iUnk10 = 0;
}
