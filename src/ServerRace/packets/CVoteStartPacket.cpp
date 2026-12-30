/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        packets/CVoteStartPacket.cpp
*  PURPOSE:     Packet 49
*
*****************************************************************************/

#include "StdInc.h"
#include "CVoteStartPacket.h"

bool CVoteStartPacket::Write ( NetServerBitStreamInterface& BitStream ) const
{
    BitStream.Write ( a );
    BitStream.Write ( b );
    BitStream.Write ( c );
    size_t sizeText = strlen ( m_szTitle );
    BitStream.Write ( static_cast < unsigned char > ( sizeText ) );
    if ( sizeText > 0 )
        BitStream.Write ( m_szTitle, sizeText );
    vector < char* > ::const_iterator iter = m_List.begin ();
    for ( ; iter != m_List.end (); iter++ )
    {
        const char* szText = *iter;
        sizeText = strlen ( szText );
        BitStream.Write ( static_cast < unsigned char > ( sizeText ) );
        if ( sizeText > 0 )
            BitStream.Write ( szText, sizeText );
    }
    return true;
}


void CVoteStartPacket::DeleteAll ( void )
{
    vector < char* > ::iterator iter = m_List.begin ();
    for ( ; iter != m_List.end (); iter++ )
    {
        delete *iter;
    }
    m_List.clear ();
}


CVoteStartPacket::CVoteStartPacket ( void )
{
    a = 0;
    b = 0;
    m_szTitle [0] = 0;
    m_szTitle [255] = 0;
}


CVoteStartPacket::CVoteStartPacket ( unsigned char ucA, unsigned char ucB, bool bC, const char* szTitle )
{
    a = ucA;
    b = ucB;
    c = bC;
    strncpy ( m_szTitle, szTitle, 255 );
}


void CVoteStartPacket::Add ( const char* szText )
{
    char* szCopy = new char [ strlen ( szText ) + 1 ];
    strcpy ( szCopy, szText );
    m_List.push_back ( szCopy );
}
