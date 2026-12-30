/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        packets/CPacket44.h
*  PURPOSE:     Packet 44
*
*****************************************************************************/

#ifndef __CPACKET44_H
#define __CPACKET44_H

#include "CPacket.h"

class CPacket44 : public CPacket
{
public:
                                    CPacket44 ( unsigned char ucA, unsigned char ucB, unsigned char ucC );
    unsigned long           GetPacketID                 ( void ) const;
    unsigned long           GetFlags                    ( void ) const;

    bool                    Write                       ( NetServerBitStreamInterface& BitStream ) const;

private:
    unsigned char a,b,c;
};

#endif
