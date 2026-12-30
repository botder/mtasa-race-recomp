/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        packets/CRelayPacket.cpp
*  PURPOSE:     Packet 59
*
*****************************************************************************/

#include "StdInc.h"
#include "CRelayPacket.h"

unsigned long CRelayPacket::GetPacketID ( void ) const
{
    return 59;
}


unsigned long CRelayPacket::GetFlags ( void ) const
{
    return 0;
}


bool CRelayPacket::Read ( NetServerBitStreamInterface& BitStream )
{
    if ( m_pBuffer )
    {
        BitStream.Read ( m_ucType );
        BitStream.Read ( m_usLength );
        if ( m_usLength != 0 )
        {
            BitStream.Read ( m_pBuffer, ( m_usLength <= m_usBufferSize ) ? m_usLength : m_usBufferSize );
        }
        return true;
    }
    return false;
}


bool CRelayPacket::Write ( NetServerBitStreamInterface& BitStream ) const
{
    if ( m_usLength != 0 )
    {
        BitStream.Write ( m_ucType );
        BitStream.Write ( m_usLength );
        BitStream.Write ( m_pBuffer, m_usLength );
        return true;
    }
    return false;
}


CRelayPacket::CRelayPacket ( void )
{
    m_ucType = 0;
    m_pBuffer = NULL;
    m_usBufferSize = 0;
    m_usLength = 0;
    m_pBuffer = new char [1024];
    memset ( m_pBuffer, 0, 1024 );
    m_usBufferSize = 1024;
}


CRelayPacket::~CRelayPacket ( void )
{
    if ( m_pBuffer )
    {
        delete [] m_pBuffer;
        m_pBuffer = NULL;
        m_usBufferSize = 0;
        m_usLength = 0;
    }
}
