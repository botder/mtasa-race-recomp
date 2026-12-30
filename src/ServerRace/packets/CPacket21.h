/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        packets/CPacket21.h
*  PURPOSE:     Packet 21
*
*****************************************************************************/

#ifndef __CPACKET21_H
#define __CPACKET21_H

#include "CPacket.h"

class CPacket21 : public CPacket
{
public:
                                    CPacket21 ( void );
                                    CPacket21 ( unsigned char ucA, unsigned char ucB );
    unsigned long           GetPacketID                 ( void ) const                                              { return 21; };
    unsigned long           GetFlags                    ( void ) const                                              { return PACKET_RELIABLE | PACKET_SEQUENCED; };

    bool                    Write                       ( NetServerBitStreamInterface& BitStream ) const;

private:
    unsigned char a,b;
};

#endif
