// Unit 0x7F14A068-0x7F14AA7C: the part of APlayerBehaviour that Nicktoons Unite! has at 0x7F0B2034.
#include <new>
#include "toshi/TTextureNames.h"
#include "game/AAINetwork.h"
#include "game/AAIWaypoint.h"
#include "toshi/Defines.h"
#include "toshi/T2DList.h"
#include "toshi/T2Vector.h"
#include "toshi/TVector4.h"
#include "toshi/T2DynamicVector.h"
#include "toshi/TStack.h"

template void T2Vector<AAINodeHash::NodeRef, 500>::Clear();

class TUnk7F14A068 {
public:
    void Unk7F14A220();

    TUINT8 m_aUnk000[0xFB8];
    TBOOL m_bUnkFB8;
};

extern TUnk7F14A068 *lbl_801355DC;

template <>
T2DList<AAIWaypoint>::Iterator T2DList<AAIWaypoint>::Begin() const
{
    return Iterator(m_oRoot.m_pNext);
}

template <>
TUINT T2DList<AAIWaypoint>::Size() const
{
    return T2GenericDList::Size();
}

void TUnk7F14A068::Unk7F14A220()
{
    m_bUnkFB8 = TFALSE;
    if (lbl_801355DC == this)
        lbl_801355DC = TNULL;
}
