/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        packets/CPacket66.cpp
*  PURPOSE:     Packet 66
*
*****************************************************************************/

#include "StdInc.h"
#include "CPacket66.h"

bool CPacket66::Write ( NetServerBitStreamInterface& BitStream ) const
{
    BitStream.Write ( a );
    return true;
}
