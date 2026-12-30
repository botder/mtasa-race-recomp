/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        packets/CPacket29.cpp
*  PURPOSE:     Packet 29
*
*****************************************************************************/

#include "StdInc.h"
#include "CPacket29.h"

bool CPacket29::Write ( NetServerBitStreamInterface& BitStream ) const
{
    BitStream.Write ( a );
    BitStream.Write ( b );
    return true;
}


bool CPacket29::Read ( NetServerBitStreamInterface& BitStream )
{
    BitStream.Read ( b );
    return true;
}


CPacket29::CPacket29 ( void )
{
    a = 0;
    b = 0;
}
