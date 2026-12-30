/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        packets/CPacket51.h
*  PURPOSE:     Packet 51
*
*****************************************************************************/

#ifndef __CPACKET51_H
#define __CPACKET51_H

#include "CPacket.h"

class CPacket51 : public CPacket
{
public:
                                    CPacket51 ( void ) { a = 0xFF; };
                                    CPacket51 ( unsigned char ucA, unsigned char ucB, unsigned char ucC )   { a = ucA; b = ucB; c = ucC; };
    unsigned char           GetVote                     ( void ) const                                              { return a; };
    unsigned long           GetPacketID                 ( void ) const                                              { return 51; };
    unsigned long           GetFlags                    ( void ) const                                              { return PACKET_RELIABLE | PACKET_SEQUENCED; };

    bool                    Read                        ( NetServerBitStreamInterface& BitStream );
    bool                    Write                       ( NetServerBitStreamInterface& BitStream ) const;

private:
    unsigned char a, b, c;
};

#endif
