/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        packets/CPacket71.cpp
*  PURPOSE:     Packet 71
*
*****************************************************************************/

#include "StdInc.h"
#include "CPacket71.h"

bool CPacket71::Write ( NetServerBitStreamInterface& BitStream ) const
{
    BitStream.Write ( id );
    BitStream.Write ( a.fX );
    BitStream.Write ( a.fY );
    BitStream.Write ( a.fZ );
    BitStream.Write ( b.fX );
    BitStream.Write ( b.fY );
    BitStream.Write ( b.fZ );
    return true;
}


unsigned long CPacket71::GetPacketID ( void ) const
{
    return 71;
}


unsigned long CPacket71::GetFlags ( void ) const
{
    return PACKET_RELIABLE | PACKET_SEQUENCED;
}


CPacket71::CPacket71 ( unsigned char ucPlayerID, const CVector& vecA, const CVector& vecB )
{
    id = ucPlayerID;
    a = vecA;
    b = vecB;
}
