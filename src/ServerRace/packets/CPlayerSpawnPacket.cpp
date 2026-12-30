/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        packets/CPlayerSpawnPacket.cpp
*  PURPOSE:     Packet 27
*
*****************************************************************************/

#include "StdInc.h"
#include "CPlayerSpawnPacket.h"

bool CPlayerSpawnPacket::Write ( NetServerBitStreamInterface& BitStream ) const
{
    BitStream.Write ( id );
    BitStream.Write ( v.fX );
    BitStream.Write ( v.fY );
    BitStream.Write ( v.fZ );
    BitStream.Write ( m );
    BitStream.Write ( static_cast < unsigned char > ( u + 0x70 ) );
    BitStream.Write ( c );
    return true;
}


CPlayerSpawnPacket::CPlayerSpawnPacket ( unsigned char ucPlayerID, const CVector& vecPosition, unsigned short usRotation, unsigned short usModel, unsigned long ulColor )
{
    id = ucPlayerID;
    v = vecPosition;
    m = usRotation;
    u = usModel;
    c = ulColor;
}
