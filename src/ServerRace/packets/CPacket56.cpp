/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        packets/CPacket56.cpp
*  PURPOSE:     Packet 56
*
*****************************************************************************/

#include "StdInc.h"
#include "CPacket56.h"

unsigned long CPacket56::GetPacketID ( void ) const
{
    return 56;
}


unsigned long CPacket56::GetFlags ( void ) const
{
    return 1;
}


bool CPacket56::Write ( NetServerBitStreamInterface& BitStream ) const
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


CPacket56::CPacket56 ( unsigned char ucA, unsigned char ucB, bool bC )
{
    a = ucA;
    b = ucB;
    c = bC;
}


CPacket56::~CPacket56 ( void )
{
}
