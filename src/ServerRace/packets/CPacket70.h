/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        packets/CPacket70.h
*  PURPOSE:     Packet 70
*
*****************************************************************************/

#ifndef __CPACKET70_H
#define __CPACKET70_H

#include "CPacket.h"

class CPacket70 : public CPacket
{
public:
                            CPacket70                   ( unsigned char ucValue )                                   { a = ucValue; };

    unsigned long           GetPacketID                 ( void ) const                                              { return 70; };
    unsigned long           GetFlags                    ( void ) const                                              { return PACKET_RELIABLE | PACKET_SEQUENCED; };

    bool                    Write                       ( NetServerBitStreamInterface& BitStream ) const;

private:
    unsigned char a;
};

#endif
