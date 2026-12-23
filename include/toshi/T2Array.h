#ifndef TOSHI_T2ARRAY_H
#define TOSHI_T2ARRAY_H

#include "toshi/Defines.h"

// An array of a fixed size as a class of its own (OpenBarnyard's T2Array).
// An item's address is (array + offset of the item), where a plain array in
// an object gives (offset + object).
template <class T, TINT Count>
class T2Array {
public:
    T &operator[](TINT a_iIndex) { return m_aItems[a_iIndex]; }
    const T &operator[](TINT a_iIndex) const { return m_aItems[a_iIndex]; }

    T m_aItems[Count]; // 0x0
};

#endif
