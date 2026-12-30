/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        packets/CPacket51.cpp
*  PURPOSE:     Packet 51
*
*****************************************************************************/

#include "StdInc.h"
#include "CPacket51.h"

bool CPacket51::Read ( NetServerBitStreamInterface& BitStream )
{
    return BitStream.Read ( a );
}

bool CPacket51::Write ( NetServerBitStreamInterface& BitStream ) const
{
    BitStream.Write ( a );
    if ( c != 0 || b != 0 )
    {
        BitStream.Write ( b );
        if ( c != 0 )
            BitStream.Write ( c );
    }
    return true;
}
