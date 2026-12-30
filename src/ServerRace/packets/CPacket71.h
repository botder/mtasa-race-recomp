/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        packets/CPacket71.h
*  PURPOSE:     Packet 71
*
*****************************************************************************/

#ifndef __CPACKET71_H
#define __CPACKET71_H

#include "CPacket.h"

class CPacket71 : public CPacket
{
public:
                                    CPacket71 ( unsigned char ucPlayerID, const CVector& vecA, const CVector& vecB );
    unsigned long           GetPacketID                 ( void ) const;
    unsigned long           GetFlags                    ( void ) const;

    bool                    Write                       ( NetServerBitStreamInterface& BitStream ) const;

private:
    unsigned char id;
    CVector a, b;
};

#endif
