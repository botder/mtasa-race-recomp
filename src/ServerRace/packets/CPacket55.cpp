/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        packets/CPacket55.cpp
*  PURPOSE:     Packet 55
*
*****************************************************************************/

#include "StdInc.h"
#include "CPacket55.h"

unsigned long CPacket55::GetPacketID ( void ) const
{
    return 55;
}


unsigned long CPacket55::GetFlags ( void ) const
{
    return 1;
}


bool CPacket55::Write ( NetServerBitStreamInterface& BitStream ) const
{
    if ( b != 0xFD && a != 0xFD )
    {
        BitStream.Write ( b );
        BitStream.Write ( a );
        return true;
    }
    return false;
}


CPacket55::CPacket55 ( unsigned char ucA, unsigned char ucB )
{
    a = ucA;
    b = ucB;
}


CPacket55::~CPacket55 ( void )
{
}
