/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        packets/CMapInfoPacket.cpp
*  PURPOSE:     Packet 69
*
*****************************************************************************/

#include "StdInc.h"
#include "CMapInfoPacket.h"

bool CMapInfoPacket::Write ( NetServerBitStreamInterface& BitStream ) const
{
    unsigned char ucLength = static_cast < unsigned char > ( strlen ( m_szText ) );
    BitStream.Write ( ucLength );
    if ( ucLength > 0 ) BitStream.Write ( m_szText, ucLength );
    BitStream.Write ( r );
    BitStream.Write ( g );
    BitStream.Write ( b );
    BitStream.Write ( ul );
    BitStream.Write ( e );
    return true;
}


CMapInfoPacket::CMapInfoPacket ( const char* szText, unsigned char ucRed, unsigned char ucGreen, unsigned char ucBlue, unsigned long ulTime, unsigned char ucE )
{
    strncpy ( m_szText, szText, 256 );
    m_szText [255] = 0;
    r = ucRed;
    g = ucGreen;
    b = ucBlue;
    ul = ulTime;
    e = ucE;
}
