/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        packets/CAdminChatPacket.cpp
*  PURPOSE:     Packet 52
*
*****************************************************************************/

#include "StdInc.h"
#include "CAdminChatPacket.h"

unsigned long CAdminChatPacket::GetPacketID ( void ) const
{
    return 52;
}


unsigned long CAdminChatPacket::GetFlags ( void ) const
{
    return 1;
}


bool CAdminChatPacket::Read ( NetServerBitStreamInterface& BitStream )
{
    if ( m_szText )
    {
        delete [] m_szText;
        m_szText = NULL;
    }
    unsigned short usLength = 0;
    BitStream.Read ( usLength );
    if ( usLength > 0 && usLength <= 255 )
    {
        m_szText = new char [ usLength + 1 ];
        m_szText [usLength] = 0;
        BitStream.Read ( m_szText, usLength );
        return true;
    }
    return false;
}


bool CAdminChatPacket::Write ( NetServerBitStreamInterface& BitStream ) const
{
    if ( m_szText )
    {
        size_t sizeText = strlen ( m_szText );
        if ( sizeText > 0 && sizeText <= 1024 )
        {
            BitStream.Write ( static_cast < unsigned short > ( sizeText ) );
            BitStream.Write ( a );
            BitStream.Write ( m_szText, sizeText );
            return true;
        }
    }
    return false;
}


char* CAdminChatPacket::GetText ( void )
{
    return m_szText;
}


CAdminChatPacket::CAdminChatPacket ( void )
{
    m_szText = NULL;
    a = 0;
}


CAdminChatPacket::CAdminChatPacket ( unsigned char ucA, const char* szText )
{
    a = ucA;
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


CAdminChatPacket::~CAdminChatPacket ( void )
{
    if ( m_szText )
    {
        delete [] m_szText;
        m_szText = NULL;
    }
}
