/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, mods/race/Client.dll
*  FILE:        logic/CPacketHandler57.cpp
*  PURPOSE:     Handler of packet 57
*
*****************************************************************************/

#include "StdInc.h"

CPacketHandler57::CPacketHandler57 ( void )
{
    m_uiUnknown [ 0 ] = 0;
    m_uiUnknown [ 1 ] = 0;
    m_uiUnknown [ 2 ] = 0;
    m_uiUnknown [ 3 ] = 0;
}


CPacketHandler57::~CPacketHandler57 ( void )
{
}


void CPacketHandler57::ProcessPacket ( NetBitStreamInterface& bitStream )
{
    bitStream.Write ( m_uiUnknown [ 0 ] );
    bitStream.Write ( m_uiUnknown [ 1 ] );

    __int64 llUnknown;
    memset ( &llUnknown, 0, sizeof ( llUnknown ) );
    bitStream.Write ( reinterpret_cast < const char* > ( &llUnknown ), sizeof ( llUnknown ) );
}
