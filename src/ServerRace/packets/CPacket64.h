/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        packets/CPacket64.h
*  PURPOSE:     Packet 64
*
*****************************************************************************/

#ifndef __CPACKET64_H
#define __CPACKET64_H

#include "CPacket.h"

class CPacket64 : public CPacket
{
public:
                                    CPacket64 ( unsigned char ucA, unsigned char ucB, bool bC );
                                    ~CPacket64 ( void );
    unsigned long           GetPacketID                 ( void ) const;
    unsigned long           GetFlags                    ( void ) const;

    bool                    Write                       ( NetServerBitStreamInterface& BitStream ) const;

private:
    unsigned char a, b;
    bool c;
};

#endif
