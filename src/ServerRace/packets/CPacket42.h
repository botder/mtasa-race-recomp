/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        packets/CPacket42.h
*  PURPOSE:     Packet 42
*
*****************************************************************************/

#ifndef __CPACKET42_H
#define __CPACKET42_H

#include "CPacket.h"

class CPacket42 : public CPacket
{
public:
                            CPacket42                   ( unsigned long ulTime )                                    { a = ulTime; };

    unsigned long           GetPacketID                 ( void ) const                                              { return 42; };
    unsigned long           GetFlags                    ( void ) const                                              { return PACKET_RELIABLE | PACKET_SEQUENCED; };

    bool                    Write                       ( NetServerBitStreamInterface& BitStream ) const;

private:
    unsigned long a;
};

#endif
