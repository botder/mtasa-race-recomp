/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        packets/CPacket29.h
*  PURPOSE:     Packet 29
*
*****************************************************************************/

#ifndef __CPACKET29_H
#define __CPACKET29_H

#include "CPacket.h"

class CPacket29 : public CPacket
{
public:
                                    CPacket29 ( void );
    unsigned char           GetPlayerID                 ( void ) const                                              { return a; };
    void                    SetPlayerID                 ( unsigned char ucPlayerID )                                { a = ucPlayerID; };
    unsigned long           GetPacketID                 ( void ) const                                              { return 29; };
    unsigned long           GetFlags                    ( void ) const                                              { return PACKET_RELIABLE | PACKET_SEQUENCED; };

    bool                    Read                        ( NetServerBitStreamInterface& BitStream );
    bool                    Write                       ( NetServerBitStreamInterface& BitStream ) const;

private:
    unsigned char a,b;
};

#endif
