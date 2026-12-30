/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        packets/CPacket68.h
*  PURPOSE:     Packet 68
*
*****************************************************************************/

#ifndef __CPACKET68_H
#define __CPACKET68_H

#include "CPacket.h"

class CPacket68 : public CPacket
{
public:
    unsigned long           GetPacketID                 ( void ) const                                              { return 68; };
    unsigned long           GetFlags                    ( void ) const                                              { return PACKET_RELIABLE | PACKET_SEQUENCED; };

    bool                    Read                        ( NetServerBitStreamInterface& BitStream )                  { return true; };
};

#endif
