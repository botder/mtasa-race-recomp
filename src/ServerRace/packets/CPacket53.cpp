/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        packets/CPacket53.cpp
*  PURPOSE:     Packet 53
*
*****************************************************************************/

#include "StdInc.h"
#include "CPacket53.h"

unsigned long CPacket53::GetPacketID ( void ) const
{
    return 53;
}


unsigned long CPacket53::GetFlags ( void ) const
{
    return 1;
}


bool CPacket53::Read ( NetServerBitStreamInterface& BitStream )
{
    if ( m_szText )
    {
        delete [] m_szText;
        m_szText = NULL;
    }
    unsigned short usLength = 0;
    BitStream.Read ( usLength );
    if ( usLength > 0 && usLength <= 96 )
    {
        m_szText = new char [ usLength + 1 ];
        m_szText [usLength] = 0;
        BitStream.Read ( m_szText, usLength );
        RemoveUnprintable ( m_szText );
        return strlen ( m_szText ) ? true : false;
    }
    return false;
}


bool CPacket53::Write ( NetServerBitStreamInterface& BitStream ) const
{
    if ( a != 0xFF && b != 0xFF && c != 0xFF )
    {
        BitStream.Write ( a );
        BitStream.Write ( b );
        BitStream.Write ( c );
        return true;
    }
    return false;
}


CPacket53::CPacket53 ( void )
{
    a = 0xFF;
    m_szText = NULL;
    b = 0xFF;
    c = 0xFF;
}


CPacket53::CPacket53 ( unsigned char ucA, unsigned char ucB, unsigned char ucC )
{
    a = ucA;
    m_szText = NULL;
    b = ucB;
    c = ucC;
}


CPacket53::~CPacket53 ( void )
{
    if ( m_szText )
    {
        delete [] m_szText;
        m_szText = NULL;
    }
}


char* CPacket53::GetText ( void )
{
    return m_szText;
}
