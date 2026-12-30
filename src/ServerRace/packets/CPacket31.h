/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        packets/CPacket31.h
*  PURPOSE:     Packet 31
*
*****************************************************************************/

#ifndef __CPACKET31_H
#define __CPACKET31_H

#include "CPacket.h"

class CPacket31 : public CPacket
{
public:
                                    CPacket31 ( unsigned char ucValue ) { a = ucValue; };
    unsigned long           GetPacketID                 ( void ) const                                              { return 31; };
    unsigned long           GetFlags                    ( void ) const                                              { return PACKET_RELIABLE | PACKET_SEQUENCED; };

    bool                    Write                       ( NetServerBitStreamInterface& BitStream ) const;

private:
    unsigned char a;
};

#endif
