/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        packets/CPlayerTextPacket.cpp
*  PURPOSE:     Packet 62
*
*****************************************************************************/

#include "StdInc.h"
#include "CPlayerTextPacket.h"

bool CPlayerTextPacket::Read ( NetServerBitStreamInterface& BitStream )
{
    if ( m_szText ) { delete [] m_szText; m_szText = NULL; }
    BitStream.Read ( t );
    unsigned char ucLength = 0;
    BitStream.Read ( ucLength );
    if ( ucLength > 0 && ucLength <= 96 )
    {
        m_szText = new char [ ucLength + 1 ];
        m_szText [ucLength] = 0;
        BitStream.Read ( m_szText, ucLength );
        RemoveUnprintable ( m_szText );
        return strlen ( m_szText ) ? true : false;
    }
    return false;
}


bool CPlayerTextPacket::Write ( NetServerBitStreamInterface& BitStream ) const
{
    if ( m_pSourcePlayer && m_szText )
    {
        RemoveUnprintable ( m_szText );
        size_t sizeText = strlen ( m_szText );
        if ( sizeText > 0 && sizeText <= 96 )
        {
            BitStream.Write ( m_pSourcePlayer->GetID () );
            BitStream.Write ( static_cast < unsigned char > ( sizeText ) );
            BitStream.Write ( m_szText, sizeText );
            return true;
        }
    }
    return false;
}


CPlayerTextPacket::CPlayerTextPacket ( void )
{
    t = 0;
    m_szText = NULL;
}


CPlayerTextPacket::~CPlayerTextPacket ( void )
{
    if ( m_szText )
    {
        delete [] m_szText;
    }
}
