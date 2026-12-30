/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        packets/CPacket43.cpp
*  PURPOSE:     Packet 43
*
*****************************************************************************/

#include "StdInc.h"
#include "CPacket43.h"

bool CPacket43::Write ( NetServerBitStreamInterface& BitStream ) const
{
    BitStream.Write ( a );
    BitStream.Write ( b );
    BitStream.Write ( c );
    return true;
}


unsigned long CPacket43::GetPacketID ( void ) const
{
    return 43;
}


unsigned long CPacket43::GetFlags ( void ) const
{
    return PACKET_RELIABLE | PACKET_SEQUENCED;
}


CPacket43::CPacket43 ( unsigned char ucA, unsigned char ucB, unsigned long ulC )
{
    a = ucA;
    b = ucB;
    c = ulC;
}
