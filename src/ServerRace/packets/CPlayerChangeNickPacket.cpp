/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        packets/CPlayerChangeNickPacket.cpp
*  PURPOSE:     Packet 30
*
*****************************************************************************/

#include "StdInc.h"
#include "CPlayerChangeNickPacket.h"

bool CPlayerChangeNickPacket::Read ( NetServerBitStreamInterface& BitStream )
{
    if ( m_szNick ) { delete [] m_szNick; m_szNick = NULL; }
    unsigned char ucLength = 0;
    BitStream.Read ( ucLength );
    m_szNick = new char [ ucLength + 1 ];
    m_szNick [ucLength] = 0;
    if ( ucLength > 0 && ucLength <= 16 )
    {
        BitStream.Read ( m_szNick, ucLength );
        RemoveUnprintable ( m_szNick );
        size_t sizeNick = strlen ( m_szNick );
        if ( sizeNick > 0 )
        {
            if ( m_szNick [0] == '*' ) m_szNick [0] = '_';
            if ( m_szNick [0] == '<' ) m_szNick [0] = '_';
            for ( unsigned int i = 0; i < sizeNick; i++ )
            {
                if ( m_szNick [i] == ' ' ) m_szNick [i] = '_';
            }
        }
        else
        {
            return false;
        }
    }

    return true;
}


bool CPlayerChangeNickPacket::Write ( NetServerBitStreamInterface& BitStream ) const
{
    if ( m_szNick )
    {
        RemoveUnprintable ( m_szNick );
        BitStream.Write ( m_pSourcePlayer->GetID () );
        size_t sizeNick = strlen ( m_szNick );
        if ( sizeNick > 0 && sizeNick <= 255 )
        {
            BitStream.Write ( static_cast < unsigned char > ( sizeNick ) );
            BitStream.Write ( m_szNick, sizeNick );
            return true;
        }
    }
    return false;
}


CPlayerChangeNickPacket::~CPlayerChangeNickPacket ( void )
{
    if ( m_szNick )
    {
        delete [] m_szNick;
    }
}
