/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        packets/CCheckpointPacket.cpp
*  PURPOSE:     Packet 34
*
*****************************************************************************/

#include "StdInc.h"
#include "CCheckpointPacket.h"

#include <math.h>

unsigned long CCheckpointPacket::GetPacketID ( void ) const
{
    return 34;
}


unsigned long CCheckpointPacket::GetFlags ( void ) const
{
    return PACKET_RELIABLE | PACKET_SEQUENCED;
}


CCheckpointPacket::CCheckpointPacket ( unsigned char ucID, const CVector& vecPosition, unsigned char ucType, float fSize, unsigned char ucRed, unsigned char ucGreen, unsigned char ucBlue )
{
    m_ucID = ucID;
    m_vecPosition = vecPosition;
    m_ucType = ucType;
    m_fSize = fSize;
    m_ucRed = ucRed;
    m_ucGreen = ucGreen;
    m_ucBlue = ucBlue;
}


bool CCheckpointPacket::Write ( NetServerBitStreamInterface& BitStream ) const
{
    BitStream.Write ( m_ucID );
    BitStream.Write ( m_vecPosition.fX );
    BitStream.Write ( m_vecPosition.fY );
    BitStream.Write ( m_vecPosition.fZ );
    if ( m_ucType != 0 || m_fSize != 1.0f || m_ucRed != 0 || m_ucGreen != 0 || m_ucBlue != 255 )
    {
        BitStream.Write ( m_ucType );
        if ( m_fSize != 1.0f || m_ucRed != 0 || m_ucGreen != 0 || m_ucBlue != 255 )
        {
            unsigned char ucSize = static_cast < unsigned char > ( ceil ( m_fSize * 64.0f ) );
            BitStream.Write ( ucSize );
            if ( m_ucRed != 0 || m_ucGreen != 0 || m_ucBlue != 255 )
            {
                BitStream.Write ( m_ucRed );
                BitStream.Write ( m_ucGreen );
                BitStream.Write ( m_ucBlue );
            }
        }
    }
    return true;
}
