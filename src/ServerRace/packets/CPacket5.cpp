/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        packets/CPacket5.cpp
*  PURPOSE:     Packet 5
*
*****************************************************************************/

#include "StdInc.h"
#include "CPacket5.h"

bool CPacket5::Write ( NetServerBitStreamInterface& BitStream ) const
{
    BitStream.Write ( a );
    return true;
}


bool CPacket5::Read ( NetServerBitStreamInterface& BitStream )
{
    return true;
}
