/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        packets/CPacket56.h
*  PURPOSE:     Packet 56
*
*****************************************************************************/

#ifndef __CPACKET56_H
#define __CPACKET56_H

#include "CPacket.h"

class CPacket56 : public CPacket
{
public:
                                    CPacket56 ( unsigned char ucA, unsigned char ucB, bool bC );
                                    ~CPacket56 ( void );
    unsigned long           GetPacketID                 ( void ) const;
    unsigned long           GetFlags                    ( void ) const;

    bool                    Write                       ( NetServerBitStreamInterface& BitStream ) const;

private:
    unsigned char a, b;
    bool c;
};

#endif
