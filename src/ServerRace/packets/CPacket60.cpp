/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        packets/CPacket60.cpp
*  PURPOSE:     Packet 60
*
*****************************************************************************/

#include "StdInc.h"
#include "CPacket60.h"

bool CPacket60::Write ( NetServerBitStreamInterface& BitStream ) const
{
    if ( m_szText )
    {
        RemoveUnprintable ( m_szText );
        size_t sizeText = strlen ( m_szText );
        if ( sizeText > 0 && sizeText < 255 )
        {
            BitStream.Write ( static_cast < unsigned char > ( m_ulType ) );
            BitStream.Write ( static_cast < unsigned char > ( sizeText ) );
            BitStream.Write ( m_szText, sizeText );
            return true;
        }
    }
    return false;
}


unsigned long CPacket60::GetPacketID ( void ) const
{
    return 60;
}


unsigned long CPacket60::GetFlags ( void ) const
{
    return PACKET_RELIABLE | PACKET_SEQUENCED;
}


CPacket60::CPacket60 ( const char* szText )
{
    if ( szText )
    {
        m_szText = new char [ strlen ( szText ) + 1 ];
        strcpy ( m_szText, szText );
    }
    else
    {
        m_szText = NULL;
    }
    m_ulType = 1;
}


CPacket60::CPacket60 ( const char* szText, unsigned long ulType )
{
    if ( szText )
    {
        m_szText = new char [ strlen ( szText ) + 1 ];
        strcpy ( m_szText, szText );
    }
    else
    {
        m_szText = NULL;
    }
    m_ulType = ulType;
}


CPacket60::~CPacket60 ( void )
{
    if ( m_szText )
    {
        delete [] m_szText;
    }
}
