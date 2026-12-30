/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        packets/CPlayerSpawnPacket.h
*  PURPOSE:     Packet 27
*
*****************************************************************************/

#ifndef __CPLAYERSPAWNPACKET_H
#define __CPLAYERSPAWNPACKET_H

#include "CPacket.h"

class CPlayerSpawnPacket : public CPacket
{
public:
                                    CPlayerSpawnPacket ( unsigned char ucPlayerID, const CVector& vecPosition, unsigned short usRotation, unsigned short usModel, unsigned long ulColor );
    unsigned long           GetPacketID                 ( void ) const                                              { return 27; };
    unsigned long           GetFlags                    ( void ) const                                              { return PACKET_RELIABLE | PACKET_SEQUENCED; };

    bool                    Write                       ( NetServerBitStreamInterface& BitStream ) const;

private:
    unsigned char id;
    CVector v;
    unsigned short m;
    unsigned short u;
    unsigned long c;
};

#endif
