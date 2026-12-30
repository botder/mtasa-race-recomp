/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        packets/CKeysyncPacket.cpp
*  PURPOSE:     Packet 25
*
*****************************************************************************/

#include "StdInc.h"
#include "CKeysyncPacket.h"

bool CKeysyncPacket::Read ( NetServerBitStreamInterface& BitStream )
{
    BitStream.Read ( m_Keys.b0 );
    BitStream.Read ( m_Keys.b1 );
    BitStream.Read ( m_Keys.b2 );
    BitStream.Read ( m_Keys.b3 );
    BitStream.Read ( m_Keys.b4 );
    BitStream.Read ( m_Keys.b5 );
    BitStream.Read ( m_Keys.b6 );
    BitStream.Read ( m_Keys.b7 );
    BitStream.Read ( m_Keys.b8 );
    BitStream.Read ( m_Keys.b9 );
    BitStream.Read ( m_Keys.b10 );
    BitStream.Read ( m_Keys.b11 );
    BitStream.Read ( m_Keys.b12 );
    BitStream.Read ( m_Keys.b13 );
    BitStream.Read ( m_Keys.b14 );
    BitStream.Read ( m_Keys.b15 );
    BitStream.Read ( m_Keys.b16 );
    BitStream.Read ( m_Keys.b17 );
    bool bChanged;
    BitStream.Read ( bChanged );
    if ( bChanged )
        BitStream.Read ( m_Keys.s0 );
    BitStream.Read ( bChanged );
    if ( bChanged )
        BitStream.Read ( m_Keys.s1 );
    BitStream.Read ( bChanged );
    if ( bChanged )
        BitStream.Read ( m_Keys.s2 );
    BitStream.Read ( bChanged );
    if ( bChanged )
        BitStream.Read ( m_Keys.s3 );
    return true;
}


bool CKeysyncPacket::Write ( NetServerBitStreamInterface& BitStream ) const
{
    BitStream.Write ( m_ucPlayerID );
    BitStream.Write ( m_Keys.b0 );
    BitStream.Write ( m_Keys.b1 );
    BitStream.Write ( m_Keys.b2 );
    BitStream.Write ( m_Keys.b3 );
    BitStream.Write ( m_Keys.b4 );
    BitStream.Write ( m_Keys.b5 );
    BitStream.Write ( m_Keys.b6 );
    BitStream.Write ( m_Keys.b7 );
    BitStream.Write ( m_Keys.b8 );
    BitStream.Write ( m_Keys.b9 );
    BitStream.Write ( m_Keys.b10 );
    BitStream.Write ( m_Keys.b11 );
    BitStream.Write ( m_Keys.b12 );
    BitStream.Write ( m_Keys.b13 );
    BitStream.Write ( m_Keys.b14 );
    BitStream.Write ( m_Keys.b15 );
    BitStream.Write ( m_Keys.b16 );
    BitStream.Write ( m_Keys.b17 );
    if ( m_Keys.s0 != m_LastKeys.s0 )
    {
        BitStream.Write ( true );
        BitStream.Write ( m_Keys.s0 );
    }
    else
    {
        BitStream.Write ( false );
    }
    if ( m_Keys.s1 != m_LastKeys.s1 )
    {
        BitStream.Write ( true );
        BitStream.Write ( m_Keys.s1 );
    }
    else
    {
        BitStream.Write ( false );
    }
    if ( m_Keys.s2 != m_LastKeys.s2 )
    {
        BitStream.Write ( true );
        BitStream.Write ( m_Keys.s2 );
    }
    else
    {
        BitStream.Write ( false );
    }
    if ( m_Keys.s3 != m_LastKeys.s3 )
    {
        BitStream.Write ( true );
        BitStream.Write ( m_Keys.s3 );
    }
    else
    {
        BitStream.Write ( false );
    }
    return true;
}


CKeysyncPacket::CKeysyncPacket ( void )
{
    m_ucPlayerID = 0;
}
