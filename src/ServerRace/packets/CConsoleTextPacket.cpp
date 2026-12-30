/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        packets/CConsoleTextPacket.cpp
*  PURPOSE:     Packet 24
*
*****************************************************************************/

#include "StdInc.h"
#include "CConsoleTextPacket.h"

bool CConsoleTextPacket::Write ( NetServerBitStreamInterface& BitStream ) const
{
    if ( m_szText && m_pSourcePlayer )
    {
        RemoveUnprintable ( m_szText );
        size_t sizeText = strlen ( m_szText );
        if ( sizeText > 0 && sizeText <= 96 )
        {
            BitStream.Write ( t );
            BitStream.Write ( static_cast < unsigned short > ( sizeText ) );
            BitStream.Write ( m_szText, sizeText );
            return true;
        }
    }
    return false;
}


CConsoleTextPacket::CConsoleTextPacket ( void )
{
    t = 0;
    m_szText = NULL;
}


CConsoleTextPacket::~CConsoleTextPacket ( void )
{
    if ( m_szText )
    {
        delete [] m_szText;
        m_szText = NULL;
    }
}


bool CConsoleTextPacket::Read ( NetServerBitStreamInterface& BitStream )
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
