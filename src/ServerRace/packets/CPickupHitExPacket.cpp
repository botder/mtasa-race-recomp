/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        packets/CPickupHitExPacket.cpp
*  PURPOSE:     Packet 40, vehicle change
*
*****************************************************************************/

#include "StdInc.h"

bool CPickupHitExPacket::Write ( NetServerBitStreamInterface& BitStream ) const
{
    BitStream.Write ( m_ucPlayerID );
    BitStream.Write ( m_usPickupID );
    BitStream.Write ( m_bRespawns );
    BitStream.Write ( m_ucType );
    BitStream.Write ( m_usVehicle );
    BitStream.Write ( m_ulColor );
    return true;
}


CPickupHitExPacket::CPickupHitExPacket ( unsigned char ucPlayerID, unsigned short usPickupID, bool bRespawns, unsigned short usVehicle, unsigned long ulColor )
{
    m_ucPlayerID = ucPlayerID;
    m_usPickupID = usPickupID;
    m_bRespawns = bRespawns;
    m_ucType = PICKUP_TYPE_VEHICLE;
    m_usVehicle = usVehicle;
    m_ulColor = ulColor;
}
