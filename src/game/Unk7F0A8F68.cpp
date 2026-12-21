// Registers class GCSaveLoadState.
// Partly decompiled: some class layouts may still be placeholders of the right size.
#include <new>
#include "toshi/TObject.h"

class AGameState {
public:
    static TClass ms_oClass;
};

class GCSaveLoadState {
    TDECLARE_CLASS();

public:
    GCSaveLoadState() __asm__("fn_7F0ACD50");

    TUINT8 m_aUnk[0x1350];
};

TClass *GCSaveLoadState::GetClass() const { return &ms_oClass; }
TObject *GCSaveLoadState::CreateTObject() { return (TObject *)new GCSaveLoadState(); }
TObject *GCSaveLoadState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) GCSaveLoadState(); }
void GCSaveLoadState::InitialiseClass() {}
void GCSaveLoadState::DeinitialiseClass() {}
TClass GCSaveLoadState::ms_oClass("GCSaveLoadState", &AGameState::ms_oClass, GCSaveLoadState::CreateTObject, GCSaveLoadState::CreateTObjectInPlace,
                       GCSaveLoadState::InitialiseClass, GCSaveLoadState::DeinitialiseClass, 0x10000,
                       sizeof(GCSaveLoadState), 4);

struct TUnk7F0A8F68Header {
    TUINT8 m_aUnk[8];
    TINT m_iOffset;
};

struct TUnk7F0A8F68Entry {
    TINT m_iOffset;
    TUINT8 m_aUnk[4];
};

class TUnk7F0A8F68 {
public:
    TUnk7F0A8F68Header *m_pData;

    TUnk7F0A8F68Header *fn_7F0A8FA0() __asm__("fn_7F0A8FA0");
    void *fn_7F0A8FA8() __asm__("fn_7F0A8FA8");
    TUnk7F0A8F68Entry *fn_7F0A8FE0(TINT a_iIndex) __asm__("fn_7F0A8FE0");
    void *fn_7F0A9014(TUnk7F0A8F68Entry *a_pEntry) __asm__("fn_7F0A9014");
    void *fn_7F0A8F68(TINT a_iIndex) __asm__("fn_7F0A8F68");
};

void *TUnk7F0A8F68::fn_7F0A8F68(TINT a_iIndex)
{
    return fn_7F0A9014(fn_7F0A8FE0(a_iIndex));
}

TUnk7F0A8F68Header *TUnk7F0A8F68::fn_7F0A8FA0()
{
    return m_pData;
}

void *TUnk7F0A8F68::fn_7F0A8FA8()
{
    TUnk7F0A8F68Header *pHeader = fn_7F0A8FA0();
    return (TUINT8 *)m_pData + pHeader->m_iOffset;
}

TUnk7F0A8F68Entry *TUnk7F0A8F68::fn_7F0A8FE0(TINT a_iIndex)
{
    return (TUnk7F0A8F68Entry *)((TUINT8 *)fn_7F0A8FA8() + a_iIndex * 8);
}
