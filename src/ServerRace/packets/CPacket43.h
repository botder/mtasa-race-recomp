/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        packets/CPacket43.h
*  PURPOSE:     Packet 43
*
*****************************************************************************/

#ifndef __CPACKET43_H
#define __CPACKET43_H

#include "CPacket.h"

class CPacket43 : public CPacket
{
public:
                                    CPacket43 ( unsigned char ucA, unsigned char ucB, unsigned long ulC );
    unsigned long           GetPacketID                 ( void ) const;
    unsigned long           GetFlags                    ( void ) const;

    bool                    Write                       ( NetServerBitStreamInterface& BitStream ) const;

private:
    unsigned char a, b;
    unsigned long c;
};

#endif
