/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        packets/CPickupListPacket.cpp
*  PURPOSE:     Packet 38
*
*****************************************************************************/

#include "StdInc.h"
#include "CPickupListPacket.h"

bool CPickupListPacket::Write ( NetServerBitStreamInterface& BitStream ) const
{
    list < CPickup* > ::const_iterator iter = m_List.begin ();
    for ( ; iter != m_List.end (); iter++ )
    {
        BitStream.Write ( (*iter)->GetID () );
        BitStream.Write ( static_cast < unsigned char > ( (*iter)->GetType () ) );
        CVector vecTemp = (*iter)->GetPosition ();
        BitStream.Write ( vecTemp.fX );
        BitStream.Write ( vecTemp.fY );
        BitStream.Write ( vecTemp.fZ );
        if ( (*iter)->GetType () == 3 )
            BitStream.Write ( static_cast < CVehiclePickup* > ( *iter )->GetVehicleModel () );
    }
    return true;
}
