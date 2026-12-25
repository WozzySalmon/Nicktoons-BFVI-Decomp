// Unit 0x7F0C72B0-0x7F0C73AC: the packets without data that entities send
// each other.
#include <new>
#include "game/AEntityIOPacket.h"

AEntityIOPacket AEntityIOPacket::ms_oTrigger(1, TNULL);
AEntityIOPacket AEntityIOPacket::ms_oUse(2, TNULL);
AEntityIOPacket AEntityIOPacket::ms_oTouched(3, TNULL);
AEntityIOPacket AEntityIOPacket::ms_oPropAttack(7, TNULL);
AEntityIOPacket AEntityIOPacket::ms_oTurnOff(11, TNULL);
AEntityIOPacket AEntityIOPacket::ms_oOpen(12, TNULL);
AEntityIOPacket AEntityIOPacket::ms_oClose(13, TNULL);
AEntityIOPacket AEntityIOPacket::ms_oKill(14, TNULL);
