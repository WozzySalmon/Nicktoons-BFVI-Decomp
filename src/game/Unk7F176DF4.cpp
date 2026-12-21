// Unit 0x7F176DF4-0x7F176ED8: TPString16 statics, ported from Nicktoons Unite.

#include <new>
#include "toshi/TMemory.h"
#include "toshi/TPString16.h"

TFreeList TPooledString16::ms_oFreeList(sizeof(TPooledString16), 0, 64, "TPooledString16");
const TString16 TPString16::ms_sEmpty;
