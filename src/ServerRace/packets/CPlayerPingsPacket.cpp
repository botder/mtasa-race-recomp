/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        packets/CPlayerPingsPacket.cpp
*  PURPOSE:     Packet 61
*
*****************************************************************************/

#include "StdInc.h"
#include "CPlayerPingsPacket.h"

bool CPlayerPingsPacket::Write ( NetServerBitStreamInterface& BitStream ) const
{
    if ( m_List.size () > 0 )
    {
        vector < CPlayer* > ::const_iterator iter = m_List.begin ();
        for ( ; iter != m_List.end (); iter++ )
        {
            unsigned int uiPing = (*iter)->GetPing ();
            unsigned char ucPing;
            if ( uiPing > 999 && uiPing == 0 ) ucPing = 255; else ucPing = static_cast < unsigned char > ( uiPing / 4 );
            BitStream.Write ( (*iter)->GetID () );
            BitStream.Write ( ucPing );
        }
        return true;
    }
    return false;
}
