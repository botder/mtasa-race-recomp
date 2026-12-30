/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        packets/CPacket45.h
*  PURPOSE:     Packet 45, the race was stopped
*
*****************************************************************************/

#ifndef __CPACKET45_H
#define __CPACKET45_H

#include "CPacket.h"

class CPacket45 : public CPacket
{
public:
    unsigned long           GetPacketID                 ( void ) const                                              { return 45; };
    unsigned long           GetFlags                    ( void ) const                                              { return PACKET_RELIABLE | PACKET_SEQUENCED; };

    bool                    Write                       ( NetServerBitStreamInterface& BitStream ) const            { return true; };
};

#endif
