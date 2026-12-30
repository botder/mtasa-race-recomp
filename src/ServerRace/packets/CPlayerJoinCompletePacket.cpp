/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        packets/CPlayerJoinCompletePacket.cpp
*  PURPOSE:     Packet 2
*
*****************************************************************************/

#include "StdInc.h"
#include "CPlayerJoinCompletePacket.h"

bool CPlayerJoinCompletePacket::Write ( NetServerBitStreamInterface& BitStream ) const
{
    BitStream.Write ( b );
    BitStream.Write ( c );
    BitStream.Write ( a );
    return true;
}


unsigned long CPlayerJoinCompletePacket::GetPacketID ( void ) const
{
    return 2;
}


unsigned long CPlayerJoinCompletePacket::GetFlags ( void ) const
{
    return PACKET_RELIABLE | PACKET_SEQUENCED;
}


CPlayerJoinCompletePacket::CPlayerJoinCompletePacket ( unsigned char ucA, unsigned short usB, unsigned char ucC )
{
    a = ucA;
    b = usB;
    c = ucC;
}
