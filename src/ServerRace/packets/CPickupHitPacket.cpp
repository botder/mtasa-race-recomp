/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        packets/CPickupHitPacket.cpp
*  PURPOSE:     Packet 40, a player took a pickup
*
*****************************************************************************/

#include "StdInc.h"

bool CPickupHitPacket::Read ( NetServerBitStreamInterface& BitStream )
{
    BitStream.Read ( m_usPickupID );
    return true;
}


bool CPickupHitPacket::Write ( NetServerBitStreamInterface& BitStream ) const
{
    BitStream.Write ( m_ucPlayerID );
    BitStream.Write ( m_usPickupID );
    BitStream.Write ( m_bRespawns );
    BitStream.Write ( m_ucType );
    return true;
}


CPickupHitPacket::CPickupHitPacket ( void )
{
    m_ucPlayerID = 0;
    m_usPickupID = 0;
    m_bRespawns = false;
    m_ucType = 0;
}


CPickupHitPacket::CPickupHitPacket ( unsigned char ucPlayerID, unsigned short usPickupID, bool bRespawns, unsigned char ucType )
{
    m_ucPlayerID = ucPlayerID;
    m_usPickupID = usPickupID;
    m_bRespawns = bRespawns;
    m_ucType = ucType;
}
