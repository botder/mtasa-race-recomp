/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        packets/CPacket31.cpp
*  PURPOSE:     Packet 31
*
*****************************************************************************/

#include "StdInc.h"
#include "CPacket31.h"

bool CPacket31::Write ( NetServerBitStreamInterface& BitStream ) const
{
    BitStream.Write ( a );
    return true;
}
