/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        packets/CPlayerListPacket.cpp
*  PURPOSE:     Packet 23, the players on the server
*
*****************************************************************************/

#include "StdInc.h"
#include "CPlayerListPacket.h"

bool CPlayerListPacket::Write ( NetServerBitStreamInterface& BitStream ) const
{
    BitStream.Write ( m_b );
    list < CPlayer* > ::const_iterator iter = m_List.begin ();
    for ( ; iter != m_List.end (); iter++ )
    {
        CPlayer* pPlayer = *iter;
        char szNick [26] = "";
        strcpy ( szNick, pPlayer->GetNick () );
        BitStream.Write ( pPlayer->GetID () );
        unsigned char ucLength = static_cast < unsigned char > ( strlen ( szNick ) );
        BitStream.Write ( ucLength );
        if ( ucLength > 0 )
        {
            BitStream.Write ( szNick, ucLength );
        }

        if ( pPlayer->IsSpawned () )
        {
            CVehicle* pVehicle = pPlayer->GetVehicle ();
            if ( pVehicle && pVehicle->IsValidModel () )
            {
                BitStream.Write ( true );
                BitStream.Write ( pPlayer->IsDead () );
                CVector vecPosition = pVehicle->GetMatrix ().vPos;
                BitStream.Write ( vecPosition.fX );
                BitStream.Write ( vecPosition.fY );
                BitStream.Write ( vecPosition.fZ );
                BitStream.Write ( static_cast < unsigned char > ( pVehicle->GetModel () - 400 ) );
                BitStream.Write ( pVehicle->GetColor ().GetColor () );
            }
            else
            {
                BitStream.Write ( false );
                BitStream.Write ( pPlayer->IsDead () );
            }
        }
        else
        {
            BitStream.Write ( false );
            BitStream.Write ( pPlayer->IsDead () );
        }
    }
    return true;
}
