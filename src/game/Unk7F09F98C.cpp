#include <new>
#include "toshi/Defines.h"
#include "toshi/TMath.h"
#include "toshi/TMatrix44.h"
#include "toshi/TVector4.h"

extern TUINT32 lbl_8013533C __asm__("lbl_8013533C");
extern TUINT32 lbl_80135340 __asm__("lbl_80135340");

struct TUnk7F09F98CParam {
    TUINT8 m_aUnk00[0xC];
    TFLOAT m_fUnk0C;
    TFLOAT m_fUnk10;
    TFLOAT m_fUnk14;
};

struct TUnk7F09F98CBlockArray {
    TUINT8 m_aUnk00[0xC];
    TVector4 **m_pData;

    TVector4 *&operator[](TINT a_iIndex) { return m_pData[a_iIndex]; }
};

struct TUnk7F09F98CVectorArray {
    TUnk7F09F98CBlockArray m_oBlocks;

    TVector4 &operator[](TINT a_iIndex)
    {
        TINT iBlock = a_iIndex >> lbl_8013533C;
        TINT iElement = a_iIndex & lbl_80135340;
        return m_oBlocks[iBlock][iElement];
    }
};

class TUnk7F09F98C {
public:
    void RotateX(TINT a_iStart, TINT a_iEnd, TFLOAT a_fDelta, TUnk7F09F98CParam *a_pParam) __asm__("fn_7F09F98C");
    void RotateY(TINT a_iStart, TINT a_iEnd, TFLOAT a_fDelta, TUnk7F09F98CParam *a_pParam) __asm__("fn_7F09FA54");
    void RotateZ(TINT a_iStart, TINT a_iEnd, TFLOAT a_fDelta, TUnk7F09F98CParam *a_pParam) __asm__("fn_7F09FAFC");
    void Unk7F09FBC8() __asm__("fn_7F09FBC8");
    void RotateXYZ(TINT a_iStart, TINT a_iEnd, TUnk7F09F98CParam *a_pParam) __asm__("fn_7F09FBCC");

    TUINT8 m_aUnk00[0x30];
    TUnk7F09F98CVectorArray m_oVec30;
    TUnk7F09F98CVectorArray m_oVec40;
    TUINT8 m_aUnk50[0xF0];
    TFLOAT m_fUnk140;
    TFLOAT m_fUnk144;
};

struct TUnk7F09FC5CInner {
    TUINT8 m_aUnk00[0x18];
    TUnk7F09FC5CInner *m_pUnk18;
};

struct TUnk7F09FC5CItem {
    TUnk7F09FC5CInner *m_pInner;
    TUnk7F09FC5CInner *m_pUnk04;
};

struct TUnk7F09FC5CContainer {
    TUnk7F09FC5CItem **m_ppItems;
    TINT m_iCount;

    void Unk7F0A3A18() __asm__("fn_7F0A3A18");
};

struct TUnk7F09FC5CEntry {
    TMatrix44 *m_pMatrix;
    TUINT32 m_uiUnk04;
    TUnk7F09FC5CContainer *m_pContainer;
    TUINT32 m_uiUnk0C;
};

class TUnk7F09FC5C {
public:
    void Unk7F09FC5C() __asm__("fn_7F09FC5C");

    TUINT8 m_aUnk00[4];
    TINT16 m_iCount;
    TUINT8 m_aUnk06[2];
    TUnk7F09FC5CEntry *m_pEntries;
};

struct TUnk7F09FD08Target {
    TUINT8 m_aUnk00[0x14];
    TUINT32 m_uiUnk14;
    TUINT8 m_aUnk18[0x1AC - 0x18];
    TUINT32 m_uiUnk1AC;
};

struct TUnk7F09FD08Slot {
    TINT16 m_iUnk00;
    TINT16 m_iUnk02;
    TUINT32 m_uiUnk04;
    TUINT32 m_uiUnk08;
    TFLOAT m_fUnk0C;
    TUnk7F09FD08Target *m_pUnk10;
    TUINT32 m_uiFlags;

    void Unk7F0A35B8() __asm__("fn_7F0A35B8");
};

TBOOL fn_7F0A36E8(TUnk7F09FC5CContainer *a_pContainer, TFLOAT a_fDeltaTime, TUnk7F09FD08Slot *a_pSlot) __asm__("fn_7F0A36E8");

class TUnk7F09FD08;

class TUnk7F0A012CPool {
public:
    TUINT8 m_aUnk00[0xC];

    void Unk7F0A0544(TUnk7F09FD08 *a_pObj) __asm__("fn_7F0A0544");
};

class TUnk7F0A012CManager {
public:
    TUINT8 m_aUnk00[8];
    TUnk7F0A012CPool *m_pPool;

    void Unk7F0A718C(TUnk7F09FD08Target *a_pTarget) __asm__("fn_7F0A718C");
};

extern TMatrix44 lbl_800CCD50 __asm__("lbl_800CCD50");
extern TUnk7F09FC5CEntry *lbl_801353D4 __asm__("lbl_801353D4");
extern TUnk7F09FD08 *lbl_801353D8 __asm__("lbl_801353D8");
extern TUnk7F0A012CManager *lbl_8013547C __asm__("lbl_8013547C");

class TUnk7F09FD08 : public TMatrix44 {
public:
    TUnk7F09FD08() __asm__("fn_7F09FD08");
    void Init(TUnk7F09FC5C *a_pDesc) __asm__("fn_7F09FD40");
    TBOOL Update(TFLOAT a_fDeltaTime) __asm__("fn_7F09FDBC");
    void ClearCounters() __asm__("fn_7F09FF00");
    void Unk7F09FF3C();
    void Unk7F09FFF4();

    TUnk7F09FC5C *m_pDesc;
    void (*m_pfnUnk44)(TUnk7F09FD08 *, void *);
    void *m_pUnk48;
    TUnk7F09FD08Slot m_aSlots[10];
    TUINT8 m_aUnk13C[0x14];
};

void TUnk7F0A00A4(TUnk7F09FD08Target *a_pTarget, TUnk7F09FD08 *a_pObj) __asm__("fn_7F0A00A4");

void TUnk7F09F98C::RotateX(TINT a_iStart, TINT a_iEnd, TFLOAT a_fDelta, TUnk7F09F98CParam *a_pParam)
{
    TFLOAT fSin, fCos;
    TMath::SinCos(a_pParam->m_fUnk0C * a_fDelta, fSin, fCos);
    TFLOAT fPivotY = m_fUnk140;
    TFLOAT fPivotZ = m_fUnk144;
    for (TINT i = a_iStart; i < a_iEnd; i++) {
        TVector4 &v = m_oVec30[i];
        v.y -= fPivotY;
        v.z -= fPivotZ;
        TFLOAT fY = v.y;
        TFLOAT fZ = v.z;
        TFLOAT fNewY = fY * fCos - fZ * fSin;
        TFLOAT fNewZ = fY * fSin + fZ * fCos;
        v.y = fPivotY + fNewY;
        v.z = fPivotZ + fNewZ;
    }
}

void TUnk7F09F98C::RotateY(TINT a_iStart, TINT a_iEnd, TFLOAT a_fDelta, TUnk7F09F98CParam *a_pParam)
{
    TFLOAT fSin, fCos;
    TMath::SinCos(a_pParam->m_fUnk0C * a_fDelta, fSin, fCos);
    for (TINT i = a_iStart; i < a_iEnd; i++) {
        TVector4 &v = m_oVec30[i];
        TFLOAT fX = v.x;
        TFLOAT fZ = v.z;
        TFLOAT fNewX = fX * fCos + fZ * fSin;
        TFLOAT fNewZ = fZ * fCos - fX * fSin;
        v.x = fNewX;
        v.z = fNewZ;
    }
}

void TUnk7F09F98C::RotateZ(TINT a_iStart, TINT a_iEnd, TFLOAT a_fDelta, TUnk7F09F98CParam *a_pParam)
{
    TFLOAT fSin, fCos;
    TMath::SinCos(a_pParam->m_fUnk0C * a_fDelta, fSin, fCos);
    TFLOAT fPivotX = m_fUnk140;
    TFLOAT fPivotY = m_fUnk144;
    for (TINT i = a_iStart; i < a_iEnd; i++) {
        TVector4 &v = m_oVec30[i];
        v.x -= fPivotX;
        v.y -= fPivotY;
        TFLOAT fX = v.x;
        TFLOAT fY = v.y;
        TFLOAT fNewX = fX * fCos - fY * fSin;
        TFLOAT fNewY = fX * fSin + fY * fCos;
        v.x = fPivotX + fNewX;
        v.y = fPivotY + fNewY;
    }
}

void TUnk7F09F98C::Unk7F09FBC8() {}

void TUnk7F09F98C::RotateXYZ(TINT a_iStart, TINT a_iEnd, TUnk7F09F98CParam *a_pParam)
{
    for (TINT i = a_iStart; i < a_iEnd; i++) {
        TVector4 &v = m_oVec40[i];
        v.RotateX(a_pParam->m_fUnk0C);
        v.RotateY(a_pParam->m_fUnk10);
        v.RotateZ(a_pParam->m_fUnk14);
    }
}

void TUnk7F09FC5C::Unk7F09FC5C()
{
    for (TINT16 i = 0; i < m_iCount; i++) {
        (m_pEntries + i)->m_pContainer->Unk7F0A3A18();
        TUnk7F09FC5CContainer *pContainer = (m_pEntries + i)->m_pContainer;
        for (TINT j = 1; j < pContainer->m_iCount; j++) {
            TUnk7F09FC5CItem *pItem = pContainer->m_ppItems[j];
            pItem->m_pInner->m_pUnk18 = (TUnk7F09FC5CInner *)pContainer->m_ppItems[j - 1];
        }
    }
}

TUnk7F09FD08::TUnk7F09FD08()
{
    m_pDesc = TNULL;
    Identity();
}

void TUnk7F09FD08::Init(TUnk7F09FC5C *a_pDesc)
{
    m_pfnUnk44 = TNULL;
    Identity();
    m_pDesc = a_pDesc;
    for (TINT i = 0; i < m_pDesc->m_iCount; i++) {
        TUnk7F09FD08Slot &slot = m_aSlots[i];
        slot.m_pUnk10 = TNULL;
        slot.m_uiFlags = 0;
        slot.Unk7F0A35B8();
    }
}

TBOOL TUnk7F09FD08::Update(TFLOAT a_fDeltaTime)
{
    TBOOL bResult = TFALSE;
    lbl_801353D8 = this;
    for (TINT i = 0; i < m_pDesc->m_iCount; i++) {
        TUnk7F09FD08Slot &slot = m_aSlots[i];
        if (slot.m_uiFlags & 1)
            continue;
        if (slot.m_uiFlags & 2) {
            bResult = TTRUE;
            continue;
        }
        TUnk7F09FC5CEntry *pEntry = &m_pDesc->m_pEntries[i];
        lbl_801353D4 = pEntry;
        lbl_800CCD50.Multiply(*this, *pEntry->m_pMatrix);
        if (fn_7F0A36E8(pEntry->m_pContainer, a_fDeltaTime, &slot) == TTRUE) {
            bResult = TTRUE;
            continue;
        }
        if (slot.m_pUnk10 != TNULL) {
            slot.m_pUnk10->m_uiUnk1AC &= 0x6FFFFFFF;
            TUnk7F09FD08Target *pTarget = slot.m_pUnk10;
            slot.m_pUnk10 = TNULL;
            if (pTarget->m_uiUnk14 == 0) {
                lbl_8013547C->Unk7F0A718C(pTarget);
            }
        }
        slot.m_uiFlags |= 1;
    }
    lbl_801353D8 = TNULL;
    if (bResult == TFALSE) {
        if (m_pfnUnk44 != TNULL) {
            m_pfnUnk44(this, m_pUnk48);
        }
    }
    return bResult;
}

void TUnk7F09FD08::ClearCounters()
{
    for (TINT i = 0; i < m_pDesc->m_iCount; i++) {
        m_aSlots[i].m_iUnk02 = 0;
    }
}

void TUnk7F09FD08::Unk7F09FF3C()
{
    for (TINT i = 0; i < m_pDesc->m_iCount; i++) {
        TUnk7F09FD08Slot &slot = m_aSlots[i];
        if (slot.m_pUnk10 != TNULL) {
            slot.m_pUnk10->m_uiUnk1AC &= 0x6FFFFFFF;
            if (slot.m_pUnk10->m_uiUnk14 == 0) {
                TUnk7F09FD08Target *pTarget = slot.m_pUnk10;
                slot.m_pUnk10 = TNULL;
                lbl_8013547C->Unk7F0A718C(pTarget);
                slot.m_uiFlags |= 1;
            }
            slot.m_uiFlags |= 2;
        } else {
            slot.m_uiFlags |= 1;
        }
    }
}

void TUnk7F09FD08::Unk7F09FFF4()
{
    TUnk7F0A012CManager *pManager = lbl_8013547C;
    for (TINT i = 0; i < m_pDesc->m_iCount; i++) {
        TUnk7F09FD08Slot &slot = m_aSlots[i];
        if (slot.m_pUnk10 != TNULL) {
            TUnk7F09FD08Target *pTarget = slot.m_pUnk10;
            slot.m_pUnk10 = TNULL;
            pManager->Unk7F0A718C(pTarget);
        }
        slot.m_uiFlags |= 1;
    }
    if (m_pfnUnk44 != TNULL) {
        m_pfnUnk44(this, m_pUnk48);
    }
    lbl_8013547C->m_pPool->Unk7F0A0544(this);
}

void TUnk7F0A00A4(TUnk7F09FD08Target *a_pTarget, TUnk7F09FD08 *a_pObj)
{
    for (TINT i = 0; i < a_pObj->m_pDesc->m_iCount; i++) {
        TUnk7F09FD08Slot &slot = a_pObj->m_aSlots[i];
        if (a_pTarget == slot.m_pUnk10) {
            slot.m_pUnk10 = TNULL;
            slot.m_uiFlags = (slot.m_uiFlags & 0xFFFFFFFD) | 1;
        }
    }
}

static class TUnk7F0A00FC {
public:
    TUnk7F0A00FC() {}
} s_oUnk7F0A00FC;
