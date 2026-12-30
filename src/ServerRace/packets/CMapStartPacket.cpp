/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        packets/CMapStartPacket.cpp
*  PURPOSE:     Packet 41
*
*****************************************************************************/

#include "StdInc.h"
#include "CMapStartPacket.h"

bool CMapStartPacket::Write ( NetServerBitStreamInterface& BitStream ) const
{
    BitStream.Write ( a );
    BitStream.Write ( c );
    BitStream.Write ( b );
    BitStream.Write ( d );
    BitStream.Write ( e );
    if ( m_szText )
    {
        unsigned char ucLength = static_cast < unsigned char > ( strlen ( m_szText ) );
        BitStream.Write ( ucLength );
        if ( ucLength > 0 )
            BitStream.Write ( m_szText, ucLength );
    }
    else
    {
        BitStream.Write ( static_cast < unsigned char > ( 0 ) );
    }
    return true;
}


unsigned long CMapStartPacket::GetPacketID ( void ) const
{
    return 41;
}


unsigned long CMapStartPacket::GetFlags ( void ) const
{
    return PACKET_RELIABLE | PACKET_SEQUENCED;
}


CMapStartPacket::CMapStartPacket ( unsigned char ucA, unsigned char ucB, unsigned char ucC, unsigned char ucD, unsigned char ucE, const char* szText )
{
    a = ucA;
    b = ucB;
    c = ucC;
    d = ucD;
    e = ucE;
    if ( szText )
    {
        m_szText = new char [ strlen ( szText ) + 1 ];
        strcpy ( m_szText, szText );
    }
    else
    {
        m_szText = NULL;
    }
}


CMapStartPacket::~CMapStartPacket ( void )
{
    if ( m_szText )
    {
        delete [] m_szText;
        m_szText = NULL;
    }
}
