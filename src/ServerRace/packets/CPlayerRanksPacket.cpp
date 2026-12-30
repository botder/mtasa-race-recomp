/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        packets/CPlayerRanksPacket.cpp
*  PURPOSE:     Packet 46
*
*****************************************************************************/

#include "StdInc.h"
#include "CPlayerRanksPacket.h"

bool CPlayerRanksPacket::Write ( NetServerBitStreamInterface& BitStream ) const
{
    if ( m_List.size () > 0 )
    {
        list < CPlayer* > ::const_iterator iter = m_List.begin ();
        for ( ; iter != m_List.end (); iter++ )
        {
            CPlayer* pPlayer = *iter;
            BitStream.Write ( pPlayer->GetID () );
            BitStream.Write ( static_cast < unsigned char > ( pPlayer->GetRank () ) );
        }
        return true;
    }
    return false;
}
