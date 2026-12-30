/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        packets/CPacket70.cpp
*  PURPOSE:     Packet 70
*
*****************************************************************************/

#include "StdInc.h"
#include "CPacket70.h"

bool CPacket70::Write ( NetServerBitStreamInterface& BitStream ) const
{
    BitStream.Write ( a );
    return true;
}
