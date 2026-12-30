/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        packets/CPacket5.h
*  PURPOSE:     Packet 5
*
*****************************************************************************/

#ifndef __CPACKET5_H
#define __CPACKET5_H

#include "CPacket.h"

class CPacket5 : public CPacket
{
public:
                                    CPacket5 ( void ) { a = 0xFF; };
    unsigned char           GetPlayerID                 ( void ) const                                              { return a; };
    void                    SetPlayerID                 ( unsigned char ucPlayerID )                                { a = ucPlayerID; };
    unsigned long           GetPacketID                 ( void ) const                                              { return 5; };
    unsigned long           GetFlags                    ( void ) const                                              { return PACKET_RELIABLE | PACKET_SEQUENCED; };

    bool                    Read                        ( NetServerBitStreamInterface& BitStream );
    bool                    Write                       ( NetServerBitStreamInterface& BitStream ) const;

private:
    unsigned char a;
};

#endif
