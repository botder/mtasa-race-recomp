/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        packets/CPacket22.h
*  PURPOSE:     Packet 22
*
*****************************************************************************/

#ifndef __CPACKET22_H
#define __CPACKET22_H

#include "CPacket.h"

class CPacket22 : public CPacket
{
public:
    unsigned long           GetPacketID                 ( void ) const                                              { return 22; };
    unsigned long           GetFlags                    ( void ) const                                              { return PACKET_RELIABLE | PACKET_SEQUENCED; };

    bool                    Read                        ( NetServerBitStreamInterface& BitStream )                  { return true; };
};

#endif
