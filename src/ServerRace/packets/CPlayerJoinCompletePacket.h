/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        packets/CPlayerJoinCompletePacket.h
*  PURPOSE:     Packet 2
*
*****************************************************************************/

#ifndef __CPLAYERJOINCOMPLETEPACKET_H
#define __CPLAYERJOINCOMPLETEPACKET_H

#include "CPacket.h"

class CPlayerJoinCompletePacket : public CPacket
{
public:
                                    CPlayerJoinCompletePacket ( unsigned char ucA, unsigned short usB, unsigned char ucC );
    unsigned long           GetPacketID                 ( void ) const;
    unsigned long           GetFlags                    ( void ) const;

    bool                    Write                       ( NetServerBitStreamInterface& BitStream ) const;

private:
    unsigned char a;
    unsigned short b;
    unsigned char c;
};

#endif
