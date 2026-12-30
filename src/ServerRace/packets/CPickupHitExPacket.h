/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        packets/CPickupHitExPacket.h
*  PURPOSE:     Packet 40, vehicle change
*
*****************************************************************************/

#ifndef __CPICKUPHITEXPACKET_H
#define __CPICKUPHITEXPACKET_H

#include "CPickupHitPacket.h"

class CPickupHitExPacket : public CPickupHitPacket
{
public:
                            CPickupHitExPacket          ( unsigned char ucPlayerID, unsigned short usPickupID, bool bRespawns, unsigned short usVehicle, unsigned long ulColor );

    bool                    Write                       ( NetServerBitStreamInterface& BitStream ) const;

private:
    unsigned short          m_usVehicle;
    unsigned long           m_ulColor;
};

#endif
