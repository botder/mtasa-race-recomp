/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        packets/CPacket66.h
*  PURPOSE:     Packet 66
*
*****************************************************************************/

#ifndef __CPACKET66_H
#define __CPACKET66_H

#include "CPacket.h"

class CPacket66 : public CPacket
{
public:
                                    CPacket66 ( void ) { a = 0xFF; };
    unsigned long           GetPacketID                 ( void ) const                                              { return 66; };
    unsigned long           GetFlags                    ( void ) const                                              { return PACKET_RELIABLE | PACKET_SEQUENCED; };

    bool                    Write                       ( NetServerBitStreamInterface& BitStream ) const;

private:
    unsigned char a;
};

#endif
