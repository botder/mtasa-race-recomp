/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        packets/CWeaponListPacket.cpp
*  PURPOSE:     Packet 65
*
*****************************************************************************/

#include "StdInc.h"
#include "CWeaponListPacket.h"

bool CWeaponListPacket::Write ( NetServerBitStreamInterface& BitStream ) const
{
    if ( m_List.size () > 0 )
    {
        unsigned char ucType;
        vector < SWeaponItem > ::const_iterator iter = m_List.begin ();
        for ( ; iter != m_List.end (); iter++ )
        {
            unsigned long ulType = iter->p->t;
            switch ( ulType )
            {
                case 4:
                ucType = 7;
                break;
                case 13:
                case 56:
                ucType = 42;
                break;
                case 55:
                case 79:
                ucType = 73;
                break;
                case 147:
                ucType = 147;
                break;
                default:
                return false;
            }
            BitStream.Write ( ucType );
            if ( iter->p->k == 5 )
            {
                BitStream.Write ( true );
                BitStream.Write ( iter->p->u14 );
                unsigned short usCount = iter->p->us20;
                if ( usCount > 1 )
                {
                    BitStream.Write ( true );
                    BitStream.Write ( usCount );
                    BitStream.Write ( iter->p->us22 );
                }
                else
                    BitStream.Write ( false );
            }
            else
                BitStream.Write ( false );
            switch ( ulType )
            {
                case 42:
                case 73:
                BitStream.Write ( iter->b );
                break;
                case 147:
                BitStream.Write ( iter->p->us10 );
                break;
            }
            BitStream.Write ( iter->p->u8 );
        }
        return true;
    }
    return false;
}
