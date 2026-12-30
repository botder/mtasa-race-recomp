/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        packets/CPacket44.cpp
*  PURPOSE:     Packet 44
*
*****************************************************************************/

#include "StdInc.h"
#include "CPacket44.h"

bool CPacket44::Write ( NetServerBitStreamInterface& BitStream ) const
{
    BitStream.Write ( a );
    BitStream.Write ( b );
    if ( c != 0xFF ) BitStream.Write ( c );
    return true;
}


unsigned long CPacket44::GetPacketID ( void ) const
{
    return 44;
}


unsigned long CPacket44::GetFlags ( void ) const
{
    return PACKET_RELIABLE | PACKET_SEQUENCED;
}


CPacket44::CPacket44 ( unsigned char ucA, unsigned char ucB, unsigned char ucC )
{
    a = ucA;
    b = ucB;
    c = ucC;
}
