/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        packets/CPlayerJoinDataPacket.cpp
*  PURPOSE:     Packet 4
*
*****************************************************************************/

#include "StdInc.h"
#include "CPlayerJoinDataPacket.h"

bool CPlayerJoinDataPacket::Read ( NetServerBitStreamInterface& BitStream )
{
    BitStream.Read ( m_szNick, 26 );
    m_szNick [25] = 0;
    RemoveUnprintable ( m_szNick );
    BitStream.Read ( m_szPassword, 16 );
    unsigned char ucUnused = 0;
    BitStream.Read ( ucUnused );
    BitStream.Read ( m_ucVersion );
    BitStream.Read ( m_usBitStreamVersion );
    if ( m_szNick [0] == '*' || m_szNick [0] == '<' )
        m_szNick [0] = '_';
    return true;
}


CPlayerJoinDataPacket::CPlayerJoinDataPacket ( void )
{
    memset ( m_szNick, 0, sizeof ( m_szNick ) );
    memset ( m_szPassword, 0, sizeof ( m_szPassword ) );
    m_ucVersion = 0;
    m_usBitStreamVersion = 0;
}
