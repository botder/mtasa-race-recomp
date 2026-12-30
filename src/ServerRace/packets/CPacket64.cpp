/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        packets/CPacket64.cpp
*  PURPOSE:     Packet 64
*
*****************************************************************************/

#include "StdInc.h"
#include "CPacket64.h"

unsigned long CPacket64::GetPacketID ( void ) const
{
    return 64;
}


unsigned long CPacket64::GetFlags ( void ) const
{
    return 1;
}


CPacket64::CPacket64 ( unsigned char ucA, unsigned char ucB, bool bC )
{
    a = ucA;
    b = ucB;
    c = bC;
}


bool CPacket64::Write ( NetServerBitStreamInterface& BitStream ) const
{
    if ( a != 0xFD && b != 0xFD )
    {
        BitStream.Write ( b );
        BitStream.Write ( a );
        if ( c )
            BitStream.Write ( static_cast < unsigned char > ( 1 ) );
        else
            BitStream.Write ( static_cast < unsigned char > ( 0 ) );
        return true;
    }
    return false;
}


CPacket64::~CPacket64 ( void )
{
}
