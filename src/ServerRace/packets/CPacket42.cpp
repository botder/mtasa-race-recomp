/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        packets/CPacket42.cpp
*  PURPOSE:     Packet 42
*
*****************************************************************************/

#include "StdInc.h"
#include "CPacket42.h"

bool CPacket42::Write ( NetServerBitStreamInterface& BitStream ) const
{
    BitStream.Write ( a );
    return true;
}
