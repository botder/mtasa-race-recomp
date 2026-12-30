/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        packets/CPacket.cpp
*  PURPOSE:     Base class of the packets
*
*****************************************************************************/

#include "StdInc.h"
#include "CPacket.h"

CPacket::CPacket ( void )
{
    m_pSourcePlayer = NULL;
    memset ( &m_Source, 0, sizeof ( m_Source ) );
}
