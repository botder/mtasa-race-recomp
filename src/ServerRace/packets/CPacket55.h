/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        packets/CPacket55.h
*  PURPOSE:     Packet 55
*
*****************************************************************************/

#ifndef __CPACKET55_H
#define __CPACKET55_H

#include "CPacket.h"

class CPacket55 : public CPacket
{
public:
                                    CPacket55 ( unsigned char ucA, unsigned char ucB );
                                    ~CPacket55 ( void );
    unsigned long           GetPacketID                 ( void ) const;
    unsigned long           GetFlags                    ( void ) const;

    bool                    Write                       ( NetServerBitStreamInterface& BitStream ) const;

private:
    unsigned char a, b;
};

#endif
