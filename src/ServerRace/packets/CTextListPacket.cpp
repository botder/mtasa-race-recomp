/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        packets/CTextListPacket.cpp
*  PURPOSE:     Packet 47
*
*****************************************************************************/

#include "StdInc.h"
#include "CTextListPacket.h"

bool CTextListPacket::Write ( NetServerBitStreamInterface& BitStream ) const
{
    BitStream.Write ( static_cast < unsigned char > ( 0 ) );
    list < char* > ::const_iterator iter = m_List.begin ();
    for ( ; iter != m_List.end (); iter++ )
    {
        size_t sizeText = strlen ( *iter );
        if ( sizeText > 0 && sizeText <= 255 )
        {
            BitStream.Write ( static_cast < unsigned char > ( sizeText ) );
            BitStream.Write ( *iter, sizeText );
        }
    }
    return true;
}

void CTextListPacket::DeleteAll ( void )
{
    list < char* > ::iterator iter = m_List.begin ();
    for ( ; iter != m_List.end (); iter++ )
    {
        delete [] *iter;
    }
    m_List.clear ();
}

void CTextListPacket::Add ( const char* szText )
{
    char* szCopy = new char [ strlen ( szText ) + 1 ];
    strcpy ( szCopy, szText );
    m_List.push_back ( szCopy );
}
