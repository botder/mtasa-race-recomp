/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        packets/CPickupHitPacket.h
*  PURPOSE:     Packet 40, a player took a pickup
*
*****************************************************************************/

#ifndef __CPICKUPHITPACKET_H
#define __CPICKUPHITPACKET_H

#include "CPacket.h"

class CPickupHitPacket : public CPacket
{
public:
    unsigned short          GetPickupID                 ( void ) const                                              { return m_usPickupID; };

                            CPickupHitPacket            ( void );
                            CPickupHitPacket            ( unsigned char ucPlayerID, unsigned short usPickupID, bool bRespawns, unsigned char ucType );

    unsigned long           GetPacketID                 ( void ) const                                              { return 40; };
    unsigned long           GetFlags                    ( void ) const                                              { return PACKET_RELIABLE | PACKET_SEQUENCED; };

    bool                    Read                        ( NetServerBitStreamInterface& BitStream );
    bool                    Write                       ( NetServerBitStreamInterface& BitStream ) const;

protected:
    unsigned char           m_ucPlayerID;
    unsigned short          m_usPickupID;
    bool                    m_bRespawns;
    unsigned char           m_ucType;
};

#endif
