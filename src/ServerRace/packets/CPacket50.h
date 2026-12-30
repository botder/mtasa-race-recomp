/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        packets/CPacket50.h
*  PURPOSE:     Packet 50, the map vote was stopped
*
*****************************************************************************/

#ifndef __CPACKET50_H
#define __CPACKET50_H

#include "CPacket.h"

class CPacket50 : public CPacket
{
public:
    unsigned long           GetPacketID                 ( void ) const                                              { return 50; };
    unsigned long           GetFlags                    ( void ) const                                              { return PACKET_RELIABLE | PACKET_SEQUENCED; };

    bool                    Write                       ( NetServerBitStreamInterface& BitStream ) const            { return true; };
};

#endif
