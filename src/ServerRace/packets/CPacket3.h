/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        packets/CPacket3.h
*  PURPOSE:     Packet 3
*
*****************************************************************************/

#ifndef __CPACKET3_H
#define __CPACKET3_H

#include "CPacket.h"

class CPacket3 : public CPacket
{
public:
    unsigned long           GetPacketID                 ( void ) const                                              { return 3; };
    unsigned long           GetFlags                    ( void ) const                                              { return PACKET_RELIABLE | PACKET_SEQUENCED; };

    bool                    Read                        ( NetServerBitStreamInterface& BitStream )                  { return true; };
    bool                    Write                       ( NetServerBitStreamInterface& BitStream ) const            { return true; };
};

#endif
