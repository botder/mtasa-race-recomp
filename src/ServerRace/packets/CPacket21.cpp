/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        packets/CPacket21.cpp
*  PURPOSE:     Packet 21
*
*****************************************************************************/

#include "StdInc.h"
#include "CPacket21.h"

bool CPacket21::Write ( NetServerBitStreamInterface& BitStream ) const
{
    BitStream.Write ( a );
    BitStream.Write ( b );
    return true;
}


CPacket21::CPacket21 ( void )
{
    a = 0;
    b = 0;
}


CPacket21::CPacket21 ( unsigned char ucA, unsigned char ucB )
{
    a = ucA;
    b = ucB;
}
