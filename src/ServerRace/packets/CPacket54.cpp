/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        packets/CPacket54.cpp
*  PURPOSE:     Packet 54
*
*****************************************************************************/

#include "StdInc.h"
#include "CPacket54.h"

unsigned long CPacket54::GetPacketID ( void ) const
{
    return 54;
}


unsigned long CPacket54::GetFlags ( void ) const
{
    return 1;
}


bool CPacket54::Write ( NetServerBitStreamInterface& BitStream ) const
{
    if ( b != 0xFD && a != 0xFD )
    {
        BitStream.Write ( b );
        BitStream.Write ( a );
        if ( m_szText )
        {
            unsigned short usLength = static_cast < unsigned short > ( strlen ( m_szText ) );
            BitStream.Write ( usLength );
            BitStream.Write ( m_szText, usLength );
        }
        else
        {
            BitStream.Write ( static_cast < unsigned short > ( 0 ) );
        }
        return true;
    }
    return false;
}


CPacket54::CPacket54 ( unsigned char ucA, unsigned char ucB )
{
    a = ucA;
    b = ucB;
    m_szText = NULL;
}


CPacket54::CPacket54 ( unsigned char ucA, unsigned char ucB, const char* szText )
{
    a = ucA;
    b = ucB;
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


CPacket54::~CPacket54 ( void )
{
    if ( m_szText )
    {
        delete [] m_szText;
        m_szText = NULL;
    }
}
